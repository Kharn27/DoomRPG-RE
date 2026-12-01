"""Compile the original credit arithmetic, without SDL/audio/desktop owners."""
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[2]
player = (root / "src/Player.c").read_text()
game = (root / "src/Game.c").read_text()
credit = re.search(r"boolean\s+Player_addCredits\s*\([^)]*\)\s*\{[^}]*\}", player)
assert credit, "legacy credit function changed"
assert re.search(r"case EV_INCSTAT:\s*case EV_DECSTAT:", game), "legacy opcode dispatch changed"
assert re.search(r"Player_addStatusItem\s*\([^;]+arg1\s*&\s*255[^;]+\)", game), "legacy operand dispatch changed"
Path(sys.argv[1]).write_text(
    "#include <stdint.h>\n#include <stdbool.h>\n"
    "typedef bool boolean;\ntypedef struct { int credits; } Player_t;\n"
    + credit.group(0) + "\n"
    "int gcScriptLegacyCredit(int before, uint32_t arg1) {\n"
    "    Player_t p = { before };\n"
    "    Player_addCredits(&p, (int)((arg1 >> 8) & 255U));\n"
    "    return p.credits;\n}\n"
)
