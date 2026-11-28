"""Build Logitech's EZ LCD wrapper (CEzLcd, CLCD*) with the game's flags (VC++ 2005 SP1).
Sources are GitHub raw files pinned to a commit, fetched into their own empty dirs under
third_party/dl/ezlcd-<name>/ (by hand, see docs/third_party_builds.md); nothing in them is executed.
Output: third_party/build/ezlcd-<name>[-O2]/*.obj, third_party/built/ezlcd-<name>-{O2Ob1,O2}.lib
Run: python tools/third_party/build_ezlcd.py [g15ping]
The game's LCD strings are UTF-16 ("Logitech LCD"), so UNICODE/_UNICODE are defined.
"""
import os, glob, hashlib, shutil, subprocess, sys

T = os.environ.get('DAO_MSVC8_ROOT', r'C:\toolchains\msvc8')
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
TP = os.path.abspath(os.path.join(ROOT, 'third_party'))
DEFS = ['WIN32', '_WINDOWS', 'NDEBUG', 'UNICODE', '_UNICODE']

# name -> (source dir, include dirs, .cpp dirs); all relative to third_party/dl/ezlcd-<name>
SOURCES = {
    'g15ping': (['include', r'include\LCDGUI'], ['src', r'src\LCDGUI']),   # jakubsuchybio/Util-G15-ping
}

# name -> sources left out: decompiled in src/ThirdParty_LogitechLCD (the same translation unit), so the library's
# copy would only define those functions a second time
EXCLUDE = {
    'g15ping': {'LCDOutput.cpp'},   # src/ThirdParty_LogitechLCD/CLCDOutput.cpp
}

env = dict(os.environ)
env['INCLUDE'] = T + r'\VC\INCLUDE;' + T + r'\SDK\Include'
env['LIB'] = T + r'\VC\LIB;' + T + r'\SDK\Lib'
env['PATH'] = T + r'\VC\Bin;' + env['PATH']

def run(cmd, cwd):
    p = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
    return p.returncode, (p.stdout + p.stderr).strip()

def build(name, variant, opt):
    base = os.path.join(TP, 'dl', 'ezlcd-' + name)
    incs, cdirs = SOURCES[name]
    files = []
    for d in cdirs:
        files += sorted(glob.glob(os.path.join(base, d, '*.cpp')))
    files = [f for f in files if os.path.basename(f) not in EXCLUDE.get(name, ())]
    wd = os.path.join(TP, 'build', 'ezlcd-' + name + ('' if variant == 'O2Ob1' else '-' + variant))
    if os.path.exists(wd): shutil.rmtree(wd)
    os.makedirs(wd)
    args = ['/nologo', '/c'] + opt + ['/Oy', '/GS', '/EHsc', '/Gy', '/GF', '/MT', '/GR']
    args += ['/D' + d for d in DEFS] + ['/I' + os.path.join(base, i) for i in incs]
    rc, log = run([T + r'\VC\Bin\cl.exe'] + args + files, wd)
    print(name, variant, 'cl rc', rc)
    warns = [l for l in log.splitlines() if 'error' in l or 'warning' in l]
    print('\n'.join(warns[:40]) if warns else 'no warnings')
    if rc: print(log[-3000:]); sys.exit(1)
    objs = [os.path.splitext(os.path.basename(f))[0] + '.obj' for f in files]
    out = os.path.join(TP, 'built', 'ezlcd-%s-%s.lib' % (name, variant))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if os.path.exists(out): os.remove(out)
    rc, l2 = run([T + r'\VC\Bin\lib.exe', '/nologo', '/OUT:' + out] + objs, wd)
    print(l2)
    print(out, len(files), 'files:', ' '.join(os.path.basename(f) for f in files))

for n in (sys.argv[1:] or SOURCES):
    build(n, 'O2Ob1', ['/O2', '/Ob1'])
    build(n, 'O2', ['/O2'])
