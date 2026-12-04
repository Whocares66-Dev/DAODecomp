# layout.py <cpp-with-includes> <ClassName> : prints VC8 /d1reportSingleClassLayout for the class
import sys
import subprocess
import tempfile
import os

sys.path.insert(0, "tools")
import daocheck

src = os.path.abspath(sys.argv[1])
cls = sys.argv[2]
wd = tempfile.mkdtemp(prefix="lay_", dir=os.path.abspath("build"))
env = daocheck.compiler_environment(wd)
cl = str(daocheck.MSVC / "VC" / "Bin" / "cl.exe")
r = subprocess.run(
    [
        cl,
        "/nologo",
        "/c",
        "/Zs",
        "/EHsc",
        "/GR",
        "/d1reportSingleClassLayout" + cls,
        src,
    ],
    env=env,
    capture_output=True,
    text=True,
    errors="replace",
    cwd=wd,
    check=False,
)
print(r.stdout[-20000:])
print(r.stderr[-2000:])
