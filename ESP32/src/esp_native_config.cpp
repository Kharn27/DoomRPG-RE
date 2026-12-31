#include <Arduino.h>
#include <SD.h>
#include "esp_sd_audio_gate.h"
#include <stdint.h>

#include "esp_native_config.h"
#include "esp_native_config_codec.h"
#include "esp_native_backlight.h"
#include "esp_native_orientation.h"
#include "esp_main_menu_skin.h"

#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
#include "cyd_test_storage.h"
static const CydTestStorage::Guard cydTestConfigSD{};
#define SD cydTestConfigSD
#endif

namespace {
#if defined(DOOMRPG_CYD_TEST_RUNNER) && DOOMRPG_CYD_TEST_RUNNER
constexpr char kConfigPath[] = "/CYDTEST.cfg";
constexpr char kTempPath[] = "/CYDTEST.cfg.tmp";
constexpr char kBackupPath[] = "/CYDTEST.cfg.bak";
#else
constexpr char kConfigPath[] = "/DoomRPG-ESP32.cfg";
constexpr char kTempPath[] = "/DoomRPG-ESP32.cfg.tmp";
constexpr char kBackupPath[] = "/DoomRPG-ESP32.cfg.bak";
#endif
bool configSdReady = false;

struct ConfigSettings {
    uint8_t brightness;
    uint8_t orientation;
    uint8_t theme;
    uint8_t version;
};

bool readExact(const char* path, ConfigSettings* out) {
    if (out == nullptr || !SD.exists(path)) return false;
    File file = SD.open(path, FILE_READ);
    if (!file) return false;
    uint8_t bytes[ESP_NATIVE_CONFIG_BYTES];
    const bool exactLength = file.size() == ESP_NATIVE_CONFIG_BYTES;
    const bool readOk = exactLength &&
        file.read(bytes, sizeof(bytes)) == sizeof(bytes);
    file.close();
    ConfigSettings parsed{};
    if (!readOk ||
        !EspNativeConfigCodec_decodeWithTheme(bytes, sizeof(bytes),
                                     &parsed.brightness, &parsed.orientation,
                                     &parsed.theme))
        return false;
    parsed.version = bytes[4];
    *out = parsed;
    return true;
}

// Yield only between complete filesystem operations; Core0 owns a separate
// read-only audio File. Keep the existing single-writer recovery protocol.
template <typename Operation>
bool configMutation(EspSdAudioGate::MainGuard& tx, const char* name, Operation operation) {
    tx.prepareWrite();
    const bool ok = operation();
    tx.finishWrite(name);
    tx.checkpoint();
    return ok;
}

bool writeExact(EspSdAudioGate::MainGuard& tx, const char* path,
                uint8_t percent, uint8_t orientation, uint8_t theme) {
    uint8_t bytes[ESP_NATIVE_CONFIG_BYTES];
    if (!EspNativeConfigCodec_encodeWithTheme(percent, orientation, theme, bytes)) return false;
    File file;
    if (!configMutation(tx, "config-open", [&]() {
        file = SD.open(path, FILE_WRITE);
        return static_cast<bool>(file);
    })) return false;
    const bool wrote = configMutation(tx, "config-write", [&]() {
        return file.write(bytes, sizeof(bytes)) == sizeof(bytes);
    });
    (void)configMutation(tx, "config-flush", [&]() { file.flush(); return true; });
    const bool sizeOk = file.size() == sizeof(bytes);
    (void)configMutation(tx, "config-close", [&]() { file.close(); return true; });
    return wrote && sizeOk;
}

bool verify(const char* path, uint8_t percent, uint8_t orientation,
            uint8_t theme) {
    ConfigSettings actual{};
    return readExact(path, &actual) &&
           actual.version == ESP_NATIVE_CONFIG_VERSION &&
           actual.brightness == percent && actual.orientation == orientation &&
           actual.theme == theme;
}

void applyLoaded(const char* source, const ConfigSettings& loaded,
                 const char* primaryState) {
    const int rotationOk = Esp32Orientation_set(loaded.orientation);
    const int pwmOk = Esp32Backlight_setPercent(loaded.brightness);
    const int themeOk = EspMainMenuSkin_setTheme(loaded.theme);
    Serial.printf("[NATIVECONFIG] LOAD source=%s result=%s version=%u bytes=12 brightness=%u orientation=%s theme=%u primary=%s write=no\n",
                  source, rotationOk && pwmOk && themeOk ? "valid" : "hardware-rejected",
                  (unsigned)loaded.version, (unsigned)loaded.brightness,
                  loaded.orientation ? "INVERSE" : "NORMAL",
                  (unsigned)loaded.theme, primaryState);
}

/* All SD mutations are here. Never discard an intact backup when primary
 * is corrupt, and never touch the active physical orientation on failure. */
int saveSettings(uint8_t percent, uint8_t orientation, uint8_t theme) {
    bool oldMoved = false;
    if (!configSdReady || !Esp32Backlight_isReady() ||
        !Esp32Orientation_isReady() ||
        (percent != 25U && percent != 50U && percent != 75U && percent != 100U) ||
        !Esp32Orientation_valid(orientation) ||
        theme > ESP_MAIN_MENU_THEME_PHOSPHORE) {
        Serial.printf("[NATIVECONFIG] SAVE rejected brightness=%u orientation=%u sd=%d pwm=%d orientationReady=%d\n",
                      (unsigned)percent, (unsigned)orientation, configSdReady,
                      Esp32Backlight_isReady(), Esp32Orientation_isReady());
        return 0;
    }

    {
        EspSdAudioGate::MainGuard sdRead;
        if (verify(kConfigPath, percent, orientation, theme)) {
            Serial.printf("[NATIVECONFIG] SAVE unchanged brightness=%u orientation=%u version=3 theme=%u write=no\n",
                      (unsigned)percent, (unsigned)orientation, (unsigned)theme);
            return 1;
        }
    }

    // The reserve handshake must run BEFORE taking the physical SD mutex.
    EspSdAudioGate::SaveReserveGuard audioReserve;
    (void)audioReserve;
    EspSdAudioGate::MainGuard sdTransaction;
    if (SD.exists(kTempPath) && !configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kTempPath); })) {
        Serial.println("[NATIVECONFIG] SAVE failed stage=stale-temp-remove");
        return 0;
    }
    if (!writeExact(sdTransaction, kTempPath, percent, orientation, theme) ||
        !verify(kTempPath, percent, orientation, theme)) {
        (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kTempPath); });
        Serial.println("[NATIVECONFIG] SAVE failed stage=temp-write-verify");
        return 0;
    }

    sdTransaction.checkpoint();
    if (SD.exists(kConfigPath)) {
        ConfigSettings stored{};
        ConfigSettings recovered{};
        if (!readExact(kConfigPath, &stored) &&
            readExact(kBackupPath, &recovered)) {
            if (!configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kConfigPath); })) {
                (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kTempPath); });
                Serial.println("[NATIVECONFIG] SAVE failed stage=invalid-primary-remove backup=kept");
                return 0;
            }
        } else {
            if (SD.exists(kBackupPath) && !configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kBackupPath); })) {
                (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kTempPath); });
                Serial.println("[NATIVECONFIG] SAVE failed stage=stale-backup-remove");
                return 0;
            }
            if (!configMutation(sdTransaction, "config-rename", [&]() { return SD.rename(kConfigPath, kBackupPath); })) {
                (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kTempPath); });
                Serial.println("[NATIVECONFIG] SAVE failed stage=backup-rename");
                return 0;
            }
            oldMoved = true;
        }
    }

    sdTransaction.checkpoint();
    if (!configMutation(sdTransaction, "config-rename", [&]() { return SD.rename(kTempPath, kConfigPath); }) ||
        !verify(kConfigPath, percent, orientation, theme)) {
        (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kTempPath); });
        (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kConfigPath); });
        if (oldMoved) (void)configMutation(sdTransaction, "config-rename", [&]() { return SD.rename(kBackupPath, kConfigPath); });
        Serial.println("[NATIVECONFIG] SAVE failed stage=promote-or-readback rollback=attempted");
        return 0;
    }

    sdTransaction.checkpoint();
    if (SD.exists(kBackupPath)) (void)configMutation(sdTransaction, "config-remove", [&]() { return SD.remove(kBackupPath); });
    Serial.printf("[NATIVECONFIG] SAVE result=committed version=3 brightness=%u orientation=%s theme=%u bytes=12 path=%s backup=retired\n",
                  (unsigned)percent, orientation ? "INVERSE" : "NORMAL",
                  (unsigned)theme, kConfigPath);
    return 1;
}
} // namespace

extern "C" void EspNativeConfig_loadAtBoot(int sdMounted) {
    ConfigSettings loaded{};
    configSdReady = sdMounted != 0;
    /* Defaults are applied before any source is opened, even without SD. */
    (void)EspMainMenuSkin_setTheme(ESP_MAIN_MENU_THEME_CLASSIC);
    if (!configSdReady) {
        Serial.println("[NATIVECONFIG] LOAD source=default reason=sd-unavailable percent=100 orientation=NORMAL write=no");
        return;
    }
    if (readExact(kConfigPath, &loaded)) {
        applyLoaded("primary", loaded, "valid");
        return;
    }

    const bool primaryExists = SD.exists(kConfigPath);
    if (readExact(kBackupPath, &loaded)) {
        applyLoaded("backup", loaded, primaryExists ? "invalid" : "missing");
        return;
    }
    if (!primaryExists && !SD.exists(kBackupPath)) {
        Serial.println("[NATIVECONFIG] LOAD source=default reason=first-run-missing percent=100 orientation=NORMAL write=no");
    } else {
        Serial.println("[NATIVECONFIG] LOAD source=default reason=invalid-or-incomplete percent=100 orientation=NORMAL write=no");
    }
}

extern "C" int EspNativeConfig_saveBrightness(uint8_t percent) {
    return saveSettings(percent, Esp32Orientation_get(),
                        EspMainMenuSkin_getTheme());
}

extern "C" int EspNativeConfig_saveOrientation(uint8_t orientation) {
    return saveSettings(Esp32Backlight_percent(), orientation,
                        EspMainMenuSkin_getTheme());
}

extern "C" int EspNativeConfig_saveTheme(uint8_t theme) {
    return saveSettings(Esp32Backlight_percent(), Esp32Orientation_get(), theme);
}
