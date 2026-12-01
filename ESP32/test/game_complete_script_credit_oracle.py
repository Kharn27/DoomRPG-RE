"""Extract original dispatch, status switch and credit arithmetic for the host."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[2]
player = (root / "src/Player.c").read_text()
game = (root / "src/Game.c").read_text()
def extract(name):
    match = re.search(r"^(?:void|boolean)\s+" + name + r"\s*\([^)]*\)\s*\{.*?^\}", player, re.M | re.S)
    assert match, f"legacy {name} changed"
    return match.group(0)

cases = re.search(r"case EV_INCSTAT:[^\n]*\n\s*case EV_DECSTAT:[^\n]*\n\s*\{.*?\n\s*\}", game, re.S)
assert cases, "legacy opcode dispatch changed"
Path(sys.argv[1]).write_text(
    "#include <stdint.h>\n#include <stdbool.h>\n#include <stddef.h>\n#include <assert.h>\n"
    "typedef bool boolean;\ntypedef struct { int credits; } Player_t;\n"
    "typedef struct { Player_t* player; } LegacyRoot;\n"
    "typedef struct { LegacyRoot* doomRpg; } LegacyGame;\n"
    "enum { EV_INCSTAT = 21, EV_DECSTAT = 22 };\n"
    + "\n".join(f"static void Player_{n}(Player_t* p, int i) {{ (void)p; (void)i; assert(0); }}"
                for n in ("addHealth", "addArmor", "addXP")) + "\n"
    "static void Player_painEvent(Player_t* p, void* e) { (void)p; (void)e; assert(0); }\n"
    + extract("Player_addCredits") + "\n"
    + extract("Player_addStatusItem") + "\n"
    "int gcScriptLegacyCredit(int before, uint32_t operand) {\n"
    "    Player_t p = { before }; LegacyRoot root = { &p }; LegacyGame g = { &root };\n"
    "    LegacyGame* game = &g; int codeId = EV_INCSTAT; int arg1 = (int32_t)operand;\n"
    "    switch (codeId) {\n" + cases.group(0) + "\n    }\n"
    "    return p.credits;\n}\n"
)
