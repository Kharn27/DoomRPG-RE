"""Firmware provenance for real CYD tests across concurrent branches."""
Import("env")
import subprocess
from pathlib import Path
cwd=Path(env.subst("$PROJECT_DIR"))
sha=subprocess.check_output(["git","rev-parse","HEAD"],cwd=cwd,text=True).strip()
if subprocess.check_output(["git","status","--porcelain","--untracked-files=no"],cwd=cwd,text=True).strip():
    sha += "-dirty"
profile=env.subst("$PIOENV")
env.Append(CPPDEFINES=[
    ("DOOMRPG_FIRMWARE_SHA", '\\"'+sha+'\\"'),
    ("DOOMRPG_FIRMWARE_ENV", '\\"'+profile+'\\"'),
])
