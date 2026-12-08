#ifndef ESP_END_MISSION_H
#define ESP_END_MISSION_H
#include <stddef.h>
#include <stdint.h>
#include "esp_uac_bmp32.h"
#ifdef __cplusplus
extern "C" {
#endif
enum { ESP_EM_WIDTH=320, ESP_EM_HEIGHT=240, ESP_EM_ROWS=8, ESP_EM_ASSETS=29 };
typedef struct {
    const char* id;
    uint16_t x,y,w,h;
    const char* sha256;
} EspEndMissionAsset;
typedef struct {
    const char* labels[6];
    const char* values[6];
    const char* continueText;
} EspEndMissionReport;
typedef struct {
    void* context;
    int (*open)(void*,const char*,uint32_t*);
    EspUacBmpReadAt read;
    void (*close)(void*);
    int (*verify)(void*,const char*,uint8_t*,size_t);
    int (*present)(void*,uint16_t,uint16_t,const uint16_t*);
    void (*service)(void*);
} EspEndMissionIo;
typedef struct {
    uint16_t pixels[ESP_EM_ROWS*ESP_EM_WIDTH];
    uint8_t row[ESP_EM_WIDTH*4];
} EspEndMissionScratch;
enum {
    ESP_EM_OK=0, ESP_EM_INVALID, ESP_EM_OPEN, ESP_EM_HEADER,
    ESP_EM_HASH, ESP_EM_READ, ESP_EM_PRESENT, ESP_EM_TEXT
};
typedef struct {
    uint32_t drawnMask;
    int error, failedAsset;
    uint16_t validated, bands;
} EspEndMissionResult;
const EspEndMissionAsset* EspEndMission_asset(unsigned index);
int EspEndMission_hitPhysical(int x,int y);
int EspEndMission_preflight(const EspEndMissionIo*,uint8_t*,size_t,EspEndMissionResult*);
int EspEndMission_render(const EspEndMissionIo*,const EspEndMissionReport*,
                         EspEndMissionScratch*,EspEndMissionResult*);
/* P2: caller-owned physical strip and immutable app-flash background. */
int EspEndMission_renderFlash(const EspEndMissionIo*,const EspEndMissionReport*,
    const uint16_t*,size_t,uint16_t*,size_t,EspEndMissionResult*);
/* P3 SD: one open, sequential bounded reads, CRC32 per physical strip.
 * service is called only after present has finished; the file may remain
 * open but idle. The caller owns the scratch and expected CRC table. */
int EspEndMission_renderSd(const EspEndMissionIo*,const EspEndMissionReport*,
    const uint32_t*,size_t,uint16_t*,size_t,EspEndMissionResult*);
/* Packed backing uses the same validated strip compositor, with optional timing. */
typedef struct {
    uint32_t (*nowUs)(void);
    uint32_t crcUs,composeUs;
} EspEndMissionBandTiming;
int EspEndMission_renderBands(const EspEndMissionIo*,const EspEndMissionReport*,
    const uint32_t*,size_t,uint16_t*,size_t,EspEndMissionResult*,EspEndMissionBandTiming*);
/* Graphical death report: two cause lines, two location lines, duration,
 * enemies, secrets, items used, XP. All strings are caller-owned ASCII. */
typedef struct {
    const char* lines[9];
    uint8_t loadEnabled,retryEnabled,mapId,junctionEnabled,junctionConfirm;
} EspPlayerDeathReport;
/* Valid catalog IDs share the same report; Entrance retains its three original buttons. */
enum { ESP_PLAYER_DEATH_CAUSE_UNKNOWN=0, ESP_PLAYER_DEATH_CAUSE_BARREL=1,
       ESP_PLAYER_DEATH_CAUSE_MONSTER=2 };
/* Output buffers must each hold 13 bytes (12 glyphs plus NUL).
 * Name is optional; unsupported/long names fall back to MONSTER. */
void EspPlayerDeath_formatCause(unsigned cause,const char* name,
                                char first[13],char second[13]);
const char* EspPlayerDeath_locationLine(uint8_t mapId,unsigned line);
int EspPlayerDeath_hitPhysical(int x,int y,uint8_t mapId);
int EspPlayerDeath_renderSd(const EspEndMissionIo*,const EspPlayerDeathReport*,
    const uint32_t*,size_t,uint16_t*,size_t,EspEndMissionResult*);
int EspPlayerDeath_present(const EspPlayerDeathReport*);
/* Arduino WAIT_STATS adapter. A failed presentation returns to classic. */
int EspEndMission_present(const EspEndMissionReport*);
int EspEndMission_isDisplayed(void);
void EspEndMission_clearDisplayed(void);
#ifdef __cplusplus
}
class TFT_eSPI;
int EspEndMission_draw(TFT_eSPI*,const EspEndMissionReport*);
int EspPlayerDeath_draw(TFT_eSPI*,const EspPlayerDeathReport*);
#endif
#endif
