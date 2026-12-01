"""Extract original stat dispatch, health/credit arithmetic and CombatEntity helpers."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[2]
player = (root / "src/Player.c").read_text()
game = (root / "src/Game.c").read_text()
combat = (root / "src/CombatEntity.c").read_text()
def extract(name, source=player):
    match = re.search(r"^(?:void|boolean|int)\s+" + name + r"\s*\([^)]*\)\s*\{.*?^\}", source, re.M | re.S)
    assert match, f"legacy {name} changed"
    return match.group(0)

cases = re.search(r"case EV_INCSTAT:[^\n]*\n\s*case EV_DECSTAT:[^\n]*\n\s*\{.*?\n\s*\}", game, re.S)
assert cases, "legacy opcode dispatch changed"
Path(sys.argv[1]).write_text(
    "#include <stdint.h>\n#include <stdbool.h>\n#include <stddef.h>\n#include <assert.h>\n#include <stdio.h>\n#include <string.h>\n"
    "typedef bool boolean;\ntypedef struct { uint32_t param1; } CombatEntity_t;\n"
    "typedef struct { int faceCalls, messageCalls; char message[64]; } LegacyHud;\n"
    "typedef struct { LegacyHud* hud; } LegacyPlayerRoot;\n"
    "typedef struct { int credits; int currentXP; CombatEntity_t ce; LegacyPlayerRoot* doomRpg; } Player_t;\n"
    "typedef struct { Player_t* player; } LegacyRoot;\n"
    "typedef struct { LegacyRoot* doomRpg; } LegacyGame;\n"
    "enum { EV_INCSTAT = 21, EV_DECSTAT = 22 };\n"
    "#define SDL_snprintf snprintf\n"
    "static void Hud_addMessage(LegacyHud* h, const char* text) { ++h->messageCalls; snprintf(h->message,sizeof(h->message),\"%s\",text); }\n"
    "static void Player_updateDamageFaceTime(Player_t* p) { ++p->doomRpg->hud->faceCalls; }\n"
    + "\n".join(f"static void Player_{n}(Player_t* p, int i) {{ (void)p; (void)i; assert(0); }}"
                for n in ("addXP",)) + "\n"
    "static void Player_painEvent(Player_t* p, void* e) { (void)p; (void)e; assert(0); }\n"
    + "\n".join(extract(n,combat) for n in ("CombatEntity_getHealth","CombatEntity_getMaxHealth","CombatEntity_setHealth","CombatEntity_getArmor","CombatEntity_getMaxArmor","CombatEntity_setArmor")) + "\n"
    + extract("Player_addArmor") + "\n"
    + extract("Player_checkStatusItem") + "\n"
    + extract("Player_addHealth") + "\n"
    + extract("Player_addCredits") + "\n"
    + extract("Player_addStatusItem") + "\n"
    "static void run(Player_t* p, uint32_t operand, int codeId) {\n"
    "    LegacyRoot root = { p }; LegacyGame g = { &root };\n"
    "    LegacyGame* game = &g; int arg1 = (int32_t)operand;\n"
    "    switch (codeId) {\n" + cases.group(0) + "\n    }\n}\n"
    "int gcScriptLegacyCredit(int before, uint32_t operand) {\n"
    "    Player_t p = {.credits=before}; run(&p,operand,EV_INCSTAT); return p.credits;\n}\n"
    "uint32_t gcScriptLegacyHealth(uint32_t before, uint32_t operand, char* message, size_t cap) {\n"
    "    LegacyHud h = {0}; LegacyPlayerRoot root = { &h };\n"
    "    Player_t p = {.ce={before},.doomRpg=&root}; run(&p,operand,EV_INCSTAT);\n"
    "    assert(h.faceCalls == (((operand >> 8) & 255U) != 0U));\n"
    "    assert(h.messageCalls == (CombatEntity_getHealth(&p.ce) > (int)(before & 255U)));\n"
    "    snprintf(message,cap,\"%s\",h.message); return p.ce.param1;\n}\n"
    "uint32_t gcScriptLegacyDebit(uint32_t before, uint32_t operand) {\n"
    "    LegacyHud h = {0}; LegacyPlayerRoot root = { &h };\n"
    "    Player_t p = {.ce={before},.doomRpg=&root}; run(&p,operand,EV_DECSTAT);\n"
    "    assert(!h.faceCalls && !h.messageCalls); return p.ce.param1;\n}\n"
    "int gcScriptLegacyCheck(uint32_t param1, int credits, uint32_t operand) {\n"
    "    LegacyHud h = {0}; LegacyPlayerRoot root = { &h };\n"
    "    Player_t p = {.credits=credits,.ce={param1},.doomRpg=&root};\n"
    "    return Player_checkStatusItem(&p, operand & 255U, (operand >> 8U) & 255U);\n}\n"
)
