# UAC SD P3c — four-action artwork (pending CYD)

P3b capture platformio-device-monitor-261203-121535.log: Entrance and Sector 1
both DRAW PASS, 30/30 bands, 153600 bytes, one open, 5120 B scratch,
210039/207591 us, file closed and scratch freed. Sector 1 used intentionally
procedural buttons; user requests same graphical style as Entrance.
Sector 1 Junction route was repeatedly refused at target-spawn status=4;
source world preserved. Retry succeeded. Route bug tracked separately; no
gameplay dispatch, checkpoint or save changes here.

P3c adds precomposed player_death_four_actions.rgb565 (153600 bytes,
SHA256 a5cb66e00f6167dd340d40f0d8b6fce53b1f591f443aa3e3b7f461fe339d6ba6).
Derived from the canonical V2 art, preserving every pixel outside
x16..303 y194..227. Original three textured buttons reused; Junction
uses neutral MENU plate texture with offline lettering. Four-action geometry
and action IDs unchanged. Disabled dimming and late confirmation alone
are overlays. Entrance remains byte-identical; separate CRC table (120 B),
same one-open 30-read 5120 B strip contract, no full framebuffer.
Export and build verify the derived file deterministically.
Host oracle checks exact artwork, both variants and wrong/corrupt SD assets.
Local pixel composition and Git blob fingerprint verified; full build/CI
and physical validation pending. Copy the new RGB565 file to
/doomrpg/img/ on SD before testing. Keep original file for Entrance.
