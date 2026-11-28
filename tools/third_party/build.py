import os, subprocess, shutil, json, glob, sys
T = r'C:\toolchains\msvc8'
TP = r'C:\project\DAODecomp\third_party'
env = dict(os.environ)
env['INCLUDE'] = T + r'\VC\INCLUDE;' + T + r'\SDK\Include'
env['LIB'] = T + r'\VC\LIB;' + T + r'\SDK\Lib'
env['PATH'] = T + r'\VC\Bin;' + env['PATH']
BASE = ['/nologo','/c','/O2','/Oy','/GS','/EHsc','/Gy','/GF','/MT','/GR']
BASE_OB1 = ['/nologo','/c','/O2','/Ob1','/Oy','/GS','/EHsc','/Gy','/GF','/MT','/GR']
results = []

def build(libname, srcdir, files, defs, extra_inc=(), base_flags=BASE):
    wd = os.path.join(TP, 'build', libname)
    if os.path.exists(wd): shutil.rmtree(wd)
    os.makedirs(wd)
    rec = dict(lib=libname+'.lib', srcdir=srcdir, files=files, defs=defs, ok=False, log='')
    args = base_flags + ['/D'+d for d in defs] + ['/I'+i for i in extra_inc]
    cmd = [T+r'\VC\Bin\cl.exe'] + args + [os.path.join(srcdir, f) for f in files]
    p = subprocess.run(cmd, cwd=wd, env=env, capture_output=True, text=True)
    rec['cl'] = 'cl ' + ' '.join(args) + ' ' + ' '.join(files)
    rec['log'] = (p.stdout + p.stderr).strip()
    if p.returncode == 0:
        objs = [os.path.splitext(os.path.basename(f))[0] + '.obj' for f in files]
        out = os.path.join(TP, 'built', libname + '.lib')
        if os.path.exists(out): os.remove(out)
        q = subprocess.run([T+r'\VC\Bin\lib.exe','/nologo','/OUT:'+out] + objs, cwd=wd, env=env, capture_output=True, text=True)
        rec['lib_cmd'] = 'lib /nologo /OUT:%s.lib %s' % (libname, ' '.join(objs))
        rec['log'] += '\n' + (q.stdout+q.stderr).strip()
        rec['ok'] = q.returncode == 0
    results.append(rec)
    print(libname, 'OK' if rec['ok'] else 'FAIL'); 
    if not rec['ok']: print(rec['log'][-1500:])

S = TP + r'\src'
# zlib
zs = S + r'\zlib-1.2.3\zlib-1.2.3'
zfiles = [f+'.c' for f in 'adler32 compress crc32 deflate inffast inflate inftrees trees uncompr zutil'.split()]
build('zlib-1.2.3', zs, zfiles, [])
build('zlib-1.2.3-O2Ob1', zs, zfiles, [], base_flags=BASE_OB1)
# jpeg
js = S + r'\libjpeg-6b\jpeg-6b'
core = ('jcapimin jcapistd jccoefct jccolor jcdctmgr jchuff jcinit jcmainct jcmarker jcmaster jcomapi jcparam jcphuff jcprepct jcsample jctrans '
        'jdapimin jdapistd jdatadst jdatasrc jdcoefct jdcolor jddctmgr jdhuff jdinput jdmainct jdmarker jdmaster jdmerge jdphuff jdpostct jdsample jdtrans '
        'jerror jfdctflt jfdctfst jfdctint jidctflt jidctfst jidctint jidctred jquant1 jquant2 jutils jmemmgr').split()
for var in ('nobs','ansi'):
    name = 'libjpeg-6b-jmem'+var
    cfg = os.path.join(TP,'build','_jconfig_'+var)
    os.makedirs(cfg, exist_ok=True)
    shutil.copyfile(js+r'\jconfig.vc', cfg+r'\jconfig.h')
    build(name, js, [f+'.c' for f in core] + ['jmem%s.c' % var], [], [cfg])
    if var == 'nobs':
        build(name + '-O2Ob1', js, [f+'.c' for f in core] + ['jmem%s.c' % var], [], [cfg], base_flags=BASE_OB1)
# tinyxml
for ver in ('2.4.3','2.3.4'):
    ts = S + r'\tinyxml-%s\tinyxml' % ver
    for stl in (True, False):
        build('tinyxml-%s-%s' % (ver, 'stl' if stl else 'nostl'), ts,
              ['tinyxml.cpp','tinystr.cpp','tinyxmlerror.cpp','tinyxmlparser.cpp'], ['TIXML_USE_STL'] if stl else [])
# expat
for ver in ('1.95.8','2.0.0','2.0.1'):
    es = S + r'\expat-%s\expat-%s\lib' % (ver, ver)
    build('expat-%s-wchar' % ver, es, ['xmlparse.c','xmlrole.c','xmltok.c'],
          ['XML_UNICODE_WCHAR_T','XML_UNICODE','COMPILED_FROM_DSP','XML_STATIC'])

# follow-up builds
for ver in ('2.4.0','2.4.1','2.4.2'):
    ts = (S + '/tinyxml-%s/tinyxml' % ver).replace('/', chr(92))
    build('tinyxml-%s-stl' % ver, ts, ['tinyxml.cpp','tinystr.cpp','tinyxmlerror.cpp','tinyxmlparser.cpp'], ['TIXML_USE_STL'])
es = (S + '/expat-1.95.8/expat-1.95.8/lib').replace('/', chr(92))
W = ['XML_UNICODE_WCHAR_T','XML_UNICODE','XML_STATIC']
F = ['xmlparse.c','xmlrole.c','xmltok.c']
CFG = ['XML_CONTEXT_BYTES=1024','BYTEORDER=1234','HAVE_MEMMOVE']
build('expat-1.95.8-wchar-dtd-ns', es, F, ['XML_UNICODE_WCHAR_T','XML_UNICODE','COMPILED_FROM_DSP','XML_STATIC'])
build('expat-1.95.8-wchar-dtd', es, F, W+CFG+['XML_DTD'])
build('expat-1.95.8-wchar-ns', es, F, W+CFG+['XML_NS'])
build('expat-1.95.8-wchar-plain', es, F, W+CFG)
json.dump(results, open(TP+r'\scripts\results.json','w'), indent=1)
