import sys, os, subprocess
repo = os.getcwd()
msvc = r'C:\toolchains\msvc8'
env = dict(os.environ, INCLUDE=';'.join([os.path.join(repo, 'include'), msvc + r'\VC\INCLUDE', msvc + r'\SDK\Include']),
           PATH=msvc + r'\VC\Bin;' + os.environ['PATH'])
p = subprocess.run([msvc + r'\VC\Bin\cl.exe', '/nologo', '/c', '/O2', '/Oy', '/GS', '/EHsc', '/Gy', '/GF', '/MT', '/GR', '/Foscratch\\x.obj'] + sys.argv[1:],
                   env=env, capture_output=True, text=True, errors='replace')
print((p.stdout + p.stderr)[:int(os.environ.get('CLMAX', '4000'))])
