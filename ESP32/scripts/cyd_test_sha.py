"""Diagnostic-only build provenance; no production CPPDEFINES."""
Import("env")
import subprocess
from pathlib import Path
cwd=Path(env.subst("$PROJECT_DIR"))
sha=subprocess.check_output(["git","rev-parse","HEAD"],cwd=cwd,text=True).strip()
if subprocess.check_output(["git","status","--porcelain","--untracked-files=no"],cwd=cwd,text=True).strip():
    sha += "-dirty"
env.Append(CPPDEFINES=[("DOOMRPG_CYD_TEST_SHA", '\\"'+sha+'\\"')])
