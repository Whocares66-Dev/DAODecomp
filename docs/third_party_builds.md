# Third-party libraries built with VC++ 2005 SP1 (cl 14.00.50727.762)

Base flags: `/nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR`. Each .lib is built with `lib /nologo /OUT:<name>.lib *.obj` (objects listed in compile order).
INCLUDE=VC\INCLUDE;SDK\Include, LIB=VC\LIB;SDK\Lib from C:/toolchains/msvc8. Archives are in `dl/`, extracted sources in `src/<lib>-<ver>/`, objects in `build/<lib>/`. Build driver: `scripts/build.py` (nothing shipped in the archives was executed).

All builds succeeded. Source files are given relative to the extracted source dir (src\...).

## zlib-1.2.3-O2Ob1.lib (exact match)

- Status: built (matches `DAOrigins.exe` including static `deflate.c` helpers `_flush_pending`, `_fill_window`, `_deflate_stored`, `_deflate_fast`, `_deflate_slow` with 0 non-relocation byte diffs; `/O2` without `/Ob1` over-inlined static helpers)
- Source URL: https://zlib.net/fossils/zlib-1.2.3.tar.gz
- Archive SHA-256 (zlib-1.2.3.tar.gz): `1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e`
- Source dir: `src\zlib-1.2.3\zlib-1.2.3`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR adler32.c compress.c crc32.c deflate.c inffast.c inflate.c inftrees.c trees.c uncompr.c zutil.c`
- lib command: `lib /nologo /OUT:zlib-1.2.3-O2Ob1.lib adler32.obj compress.obj crc32.obj deflate.obj inffast.obj inflate.obj inftrees.obj trees.obj uncompr.obj zutil.obj`
- Files (10): adler32.c, compress.c, crc32.c, deflate.c, inffast.c, inflate.c, inftrees.c, trees.c, uncompr.c, zutil.c
- Warnings/errors: none

## libjpeg-6b-jmemnobs-O2Ob1.lib (exact match)

- Status: built (`python tools/third_party/build.py --only libjpeg`; compiled as C++ via `extern "C" { #include "*.c" }` wrappers — matches 304/304 functions in `DAOrigins.exe` with 0 non-relocation byte diffs, including `_update_box` at `0x00A012F0` and static `jchuff.c` helpers; pure C mode differed on `_update_box` and `/O2` without `/Ob1` over-inlined static helpers)
- Source URL: https://www.ijg.org/files/jpegsrc.v6b.tar.gz
- Archive SHA-256 (jpegsrc.v6b.tar.gz): `75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d`
- Source dir: `src\libjpeg-6b\jpeg-6b`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /I<dir containing jconfig.h copied from jconfig.vc> jcapimin.c ... jmemmgr.c jmemnobs.c`
- lib command: `lib /nologo /OUT:libjpeg-6b-jmemnobs-O2Ob1.lib jcapimin.obj ... jmemmgr.obj jmemnobs.obj`
- Files (46): same 46 files as `libjpeg-6b-jmemnobs.lib`
- Warnings/errors: none

## zlib-1.2.3.lib

- Status: built
- Source URL: https://zlib.net/fossils/zlib-1.2.3.tar.gz
- Archive SHA-256 (zlib-1.2.3.tar.gz): `1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e`
- Source dir: `src\zlib-1.2.3\zlib-1.2.3`
- Defines: none
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR adler32.c compress.c crc32.c deflate.c inffast.c inflate.c inftrees.c trees.c uncompr.c zutil.c`
- lib command: `lib /nologo /OUT:zlib-1.2.3.lib adler32.obj compress.obj crc32.obj deflate.obj inffast.obj inflate.obj inftrees.obj trees.obj uncompr.obj zutil.obj`
- Files (10): adler32.c, compress.c, crc32.c, deflate.c, inffast.c, inflate.c, inftrees.c, trees.c, uncompr.c, zutil.c
- Warnings/errors: none

## libjpeg-6b-jmemnobs.lib

- Status: built
- Source URL: https://www.ijg.org/files/jpegsrc.v6b.tar.gz
- Archive SHA-256 (jpegsrc.v6b.tar.gz): `75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d`
- Source dir: `src\libjpeg-6b\jpeg-6b`
- Defines: none
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:\project\DAODecomp\third_party\build\_jconfig_nobs jcapimin.c jcapistd.c jccoefct.c jccolor.c jcdctmgr.c jchuff.c jcinit.c jcmainct.c jcmarker.c jcmaster.c jcomapi.c jcparam.c jcphuff.c jcprepct.c jcsample.c jctrans.c jdapimin.c jdapistd.c jdatadst.c jdatasrc.c jdcoefct.c jdcolor.c jddctmgr.c jdhuff.c jdinput.c jdmainct.c jdmarker.c jdmaster.c jdmerge.c jdphuff.c jdpostct.c jdsample.c jdtrans.c jerror.c jfdctflt.c jfdctfst.c jfdctint.c jidctflt.c jidctfst.c jidctint.c jidctred.c jquant1.c jquant2.c jutils.c jmemmgr.c jmemnobs.c` (plus `/I<dir containing jconfig.h copied from jconfig.vc>`)
- lib command: `lib /nologo /OUT:libjpeg-6b-jmemnobs.lib jcapimin.obj jcapistd.obj jccoefct.obj jccolor.obj jcdctmgr.obj jchuff.obj jcinit.obj jcmainct.obj jcmarker.obj jcmaster.obj jcomapi.obj jcparam.obj jcphuff.obj jcprepct.obj jcsample.obj jctrans.obj jdapimin.obj jdapistd.obj jdatadst.obj jdatasrc.obj jdcoefct.obj jdcolor.obj jddctmgr.obj jdhuff.obj jdinput.obj jdmainct.obj jdmarker.obj jdmaster.obj jdmerge.obj jdphuff.obj jdpostct.obj jdsample.obj jdtrans.obj jerror.obj jfdctflt.obj jfdctfst.obj jfdctint.obj jidctflt.obj jidctfst.obj jidctint.obj jidctred.obj jquant1.obj jquant2.obj jutils.obj jmemmgr.obj jmemnobs.obj`
- Files (46): jcapimin.c, jcapistd.c, jccoefct.c, jccolor.c, jcdctmgr.c, jchuff.c, jcinit.c, jcmainct.c, jcmarker.c, jcmaster.c, jcomapi.c, jcparam.c, jcphuff.c, jcprepct.c, jcsample.c, jctrans.c, jdapimin.c, jdapistd.c, jdatadst.c, jdatasrc.c, jdcoefct.c, jdcolor.c, jddctmgr.c, jdhuff.c, jdinput.c, jdmainct.c, jdmarker.c, jdmaster.c, jdmerge.c, jdphuff.c, jdpostct.c, jdsample.c, jdtrans.c, jerror.c, jfdctflt.c, jfdctfst.c, jfdctint.c, jidctflt.c, jidctfst.c, jidctint.c, jidctred.c, jquant1.c, jquant2.c, jutils.c, jmemmgr.c, jmemnobs.c
- Warnings/errors: none

## libjpeg-6b-jmemansi.lib

- Status: built
- Source URL: https://www.ijg.org/files/jpegsrc.v6b.tar.gz
- Archive SHA-256 (jpegsrc.v6b.tar.gz): `75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d`
- Source dir: `src\libjpeg-6b\jpeg-6b`
- Defines: none
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:\project\DAODecomp\third_party\build\_jconfig_ansi jcapimin.c jcapistd.c jccoefct.c jccolor.c jcdctmgr.c jchuff.c jcinit.c jcmainct.c jcmarker.c jcmaster.c jcomapi.c jcparam.c jcphuff.c jcprepct.c jcsample.c jctrans.c jdapimin.c jdapistd.c jdatadst.c jdatasrc.c jdcoefct.c jdcolor.c jddctmgr.c jdhuff.c jdinput.c jdmainct.c jdmarker.c jdmaster.c jdmerge.c jdphuff.c jdpostct.c jdsample.c jdtrans.c jerror.c jfdctflt.c jfdctfst.c jfdctint.c jidctflt.c jidctfst.c jidctint.c jidctred.c jquant1.c jquant2.c jutils.c jmemmgr.c jmemansi.c` (plus `/I<dir containing jconfig.h copied from jconfig.vc>`)
- lib command: `lib /nologo /OUT:libjpeg-6b-jmemansi.lib jcapimin.obj jcapistd.obj jccoefct.obj jccolor.obj jcdctmgr.obj jchuff.obj jcinit.obj jcmainct.obj jcmarker.obj jcmaster.obj jcomapi.obj jcparam.obj jcphuff.obj jcprepct.obj jcsample.obj jctrans.obj jdapimin.obj jdapistd.obj jdatadst.obj jdatasrc.obj jdcoefct.obj jdcolor.obj jddctmgr.obj jdhuff.obj jdinput.obj jdmainct.obj jdmarker.obj jdmaster.obj jdmerge.obj jdphuff.obj jdpostct.obj jdsample.obj jdtrans.obj jerror.obj jfdctflt.obj jfdctfst.obj jfdctint.obj jidctflt.obj jidctfst.obj jidctint.obj jidctred.obj jquant1.obj jquant2.obj jutils.obj jmemmgr.obj jmemansi.obj`
- Files (46): jcapimin.c, jcapistd.c, jccoefct.c, jccolor.c, jcdctmgr.c, jchuff.c, jcinit.c, jcmainct.c, jcmarker.c, jcmaster.c, jcomapi.c, jcparam.c, jcphuff.c, jcprepct.c, jcsample.c, jctrans.c, jdapimin.c, jdapistd.c, jdatadst.c, jdatasrc.c, jdcoefct.c, jdcolor.c, jddctmgr.c, jdhuff.c, jdinput.c, jdmainct.c, jdmarker.c, jdmaster.c, jdmerge.c, jdphuff.c, jdpostct.c, jdsample.c, jdtrans.c, jerror.c, jfdctflt.c, jfdctfst.c, jfdctint.c, jidctflt.c, jidctfst.c, jidctint.c, jidctred.c, jquant1.c, jquant2.c, jutils.c, jmemmgr.c, jmemansi.c
- Warnings/errors: none

## tinyxml-2.4.3-stl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download
- Archive SHA-256 (tinyxml_2_4_3.zip): `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`
- Source dir: `src\tinyxml-2.4.3\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.3-stl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.3-nostl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download
- Archive SHA-256 (tinyxml_2_4_3.zip): `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`
- Source dir: `src\tinyxml-2.4.3\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.3-nostl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.3.4-stl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.3.4/tinyxml_2_3_4.zip/download
- Archive SHA-256 (tinyxml_2_3_4.zip): `f89921a9a55c37c3a470964ad9b6011baed9f5cc8d57c3a40f08526bcce07322`
- Source dir: `src\tinyxml-2.3.4\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.3.4-stl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: `tinystr.obj : warning LNK4221: no public symbols found; archive member will be inaccessible`

## tinyxml-2.3.4-nostl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.3.4/tinyxml_2_3_4.zip/download
- Archive SHA-256 (tinyxml_2_3_4.zip): `f89921a9a55c37c3a470964ad9b6011baed9f5cc8d57c3a40f08526bcce07322`
- Source dir: `src\tinyxml-2.3.4\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.3.4-nostl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## expat-1.95.8-wchar.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.8/expat-1.95.8-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.8.tar.gz): `c6aaa0b427e775a0fd5a956a75ae41e5110f22760723d9bda316100010e891ca`
- Source dir: `src\expat-1.95.8\expat-1.95.8\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.8-wchar.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-2.0.0-wchar.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/2.0.0/expat-2.0.0.tar.gz/download
- Archive SHA-256 (expat-2.0.0.tar.gz): `c4280eb80fa8e14b3f204b1d0ec67af66fa04c4f9dae9c78a1a8ee4c6f485ddd`
- Source dir: `src\expat-2.0.0\expat-2.0.0\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-2.0.0-wchar.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-2.0.0\expat-2.0.0\lib\expat_external.h(82) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-2.0.0\expat-2.0.0\lib\expat_external.h(82) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-2.0.0\expat-2.0.0\lib\expat_external.h(82) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-2.0.1-wchar.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/2.0.1/expat-2.0.1-RENAMED-VULNERABLE-PLEASE-USE-2.4.7-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-2.0.1.tar.gz): `847660b4df86e707c9150e33cd8c25bc5cd828f708c7418e765e3e983a2e5e93`
- Source dir: `src\expat-2.0.1\expat-2.0.1\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-2.0.1-wchar.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-2.0.1\expat-2.0.1\lib\expat_external.h(82) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-2.0.1\expat-2.0.1\lib\expat_external.h(82) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-2.0.1\expat-2.0.1\lib\expat_external.h(82) : warning C4005: 'XML_UNICODE' : macro redefinition`

## tinyxml-2.4.0-stl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.0/tinyxml_2_4_0.zip/download
- Archive SHA-256 (tinyxml_2_4_0.zip): `d99ad9ee00580623bb9d3b159d4a5952ad6a5260901dc011a68067bb907951c2`
- Source dir: `src\tinyxml-2.4.0\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.0-stl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.1-stl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.1/tinyxml_2_4_1.zip/download
- Archive SHA-256 (tinyxml_2_4_1.zip): `40bd3bd351055eb242d3512328086d25d678d68ba2d445e356a8eafd8edbde2a`
- Source dir: `src\tinyxml-2.4.1\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.1-stl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.2-stl.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.2/tinyxml_2_4_2.zip/download
- Archive SHA-256 (tinyxml_2_4_2.zip): `5309025b56b78369fa4e9513bd02644cac6d607d6e8e67727842013f0fe47519`
- Source dir: `src\tinyxml-2.4.2\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.2-stl.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## expat-1.95.8-wchar-dtd-ns.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.8/expat-1.95.8-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.8.tar.gz): `c6aaa0b427e775a0fd5a956a75ae41e5110f22760723d9bda316100010e891ca`
- Source dir: `src\expat-1.95.8\expat-1.95.8\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.8-wchar-dtd-ns.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.8-wchar-dtd.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.8/expat-1.95.8-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.8.tar.gz): `c6aaa0b427e775a0fd5a956a75ae41e5110f22760723d9bda316100010e891ca`
- Source dir: `src\expat-1.95.8\expat-1.95.8\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, XML_STATIC, XML_CONTEXT_BYTES=1024, BYTEORDER=1234, HAVE_MEMMOVE, XML_DTD
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D XML_STATIC /D XML_CONTEXT_BYTES=1024 /D BYTEORDER=1234 /D HAVE_MEMMOVE /D XML_DTD xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.8-wchar-dtd.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.8-wchar-ns.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.8/expat-1.95.8-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.8.tar.gz): `c6aaa0b427e775a0fd5a956a75ae41e5110f22760723d9bda316100010e891ca`
- Source dir: `src\expat-1.95.8\expat-1.95.8\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, XML_STATIC, XML_CONTEXT_BYTES=1024, BYTEORDER=1234, HAVE_MEMMOVE, XML_NS
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D XML_STATIC /D XML_CONTEXT_BYTES=1024 /D BYTEORDER=1234 /D HAVE_MEMMOVE /D XML_NS xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.8-wchar-ns.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.8-wchar-plain.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.8/expat-1.95.8-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.8.tar.gz): `c6aaa0b427e775a0fd5a956a75ae41e5110f22760723d9bda316100010e891ca`
- Source dir: `src\expat-1.95.8\expat-1.95.8\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, XML_STATIC, XML_CONTEXT_BYTES=1024, BYTEORDER=1234, HAVE_MEMMOVE
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D XML_STATIC /D XML_CONTEXT_BYTES=1024 /D BYTEORDER=1234 /D HAVE_MEMMOVE xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.8-wchar-plain.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition` / `c:\project\daodecomp\third_party\src\expat-1.95.8\expat-1.95.8\lib\expat_external.h(78) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.7-wchar-dtd-ns.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.7/expat-1.95.7.tar.gz/download
- Archive SHA-256 (expat-1.95.7.tar.gz): `c94817c67c8ff0d244092c19f5713ea8c76a9a19075ff6031d4ef93ec7b66256`
- Source dir: `src\expat-1.95.7\expat-1.95.7\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.7-wchar-dtd-ns.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.7\expat-1.95.7\lib\expat.h(90) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.6-wchar-dtd-ns.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.6/expat-1.95.6-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.6.tar.gz): `b48761f9b67715bb1f85371d0059d744a60ed71e72065da7d5326bbb04e26a92`
- Source dir: `src\expat-1.95.6\expat-1.95.6\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.6-wchar-dtd-ns.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.6\expat-1.95.6\lib\expat.h(36) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.5-wchar-dtd-ns.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.5/expat-1.95.5.tar.gz/download
- Archive SHA-256 (expat-1.95.5.tar.gz): `e36b16706ae7ed67aa6817bed6714a401616858f25b00ba978dbba333ac0180b`
- Source dir: `src\expat-1.95.5\expat-1.95.5\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.5-wchar-dtd-ns.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.5\expat-1.95.5\lib\expat.h(36) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.7-wchar-dtd-ns-O1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.7/expat-1.95.7.tar.gz/download
- Archive SHA-256 (expat-1.95.7.tar.gz): `c94817c67c8ff0d244092c19f5713ea8c76a9a19075ff6031d4ef93ec7b66256`
- Source dir: `src\expat-1.95.7\expat-1.95.7\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O1 /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.7-wchar-dtd-ns-O1.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.7\expat-1.95.7\lib\expat.h(90) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.7-wchar-dtd-ns-O2Ob1.lib (exact match)

- Status: built (`python tools/third_party/build.py --only expat`; compiled as C++ via `extern "C" { #include "*.c" }` wrappers — matches 259/259 functions in `DAOrigins.exe` with 0 non-relocation byte diffs, including `_doContent` at `0x00856940` and `_doProlog` at `0x00857650`; pure C mode differed on `_doContent`/`_doProlog` because C++ emits 1-byte `bool` ops)
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.7/expat-1.95.7.tar.gz/download
- Archive SHA-256 (expat-1.95.7.tar.gz): `c94817c67c8ff0d244092c19f5713ea8c76a9a19075ff6031d4ef93ec7b66256`
- Source dir: `src\expat-1.95.7\expat-1.95.7\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Ob1 /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.7-wchar-dtd-ns-O2Ob1.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.7\expat-1.95.7\lib\expat.h(90) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.6-wchar-dtd-ns-O1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.6/expat-1.95.6-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.6.tar.gz): `b48761f9b67715bb1f85371d0059d744a60ed71e72065da7d5326bbb04e26a92`
- Source dir: `src\expat-1.95.6\expat-1.95.6\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O1 /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.6-wchar-dtd-ns-O1.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.6\expat-1.95.6\lib\expat.h(36) : warning C4005: 'XML_UNICODE' : macro redefinition`

## expat-1.95.6-wchar-dtd-ns-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/expat/files/expat/1.95.6/expat-1.95.6-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download
- Archive SHA-256 (expat-1.95.6.tar.gz): `b48761f9b67715bb1f85371d0059d744a60ed71e72065da7d5326bbb04e26a92`
- Source dir: `src\expat-1.95.6\expat-1.95.6\lib`
- Defines: XML_UNICODE_WCHAR_T, XML_UNICODE, COMPILED_FROM_DSP, XML_STATIC
- cl command: `cl /nologo /c /O2 /Ob1 /GS /EHsc /Gy /GF /MT /GR /D XML_UNICODE_WCHAR_T /D XML_UNICODE /D COMPILED_FROM_DSP /D XML_STATIC xmlparse.c xmlrole.c xmltok.c`
- lib command: `lib /nologo /OUT:expat-1.95.6-wchar-dtd-ns-O2Ob1.lib xmlparse.obj xmlrole.obj xmltok.obj`
- Files (3): xmlparse.c, xmlrole.c, xmltok.c
- Warnings/errors: `c:\project\daodecomp\third_party\src\expat-1.95.6\expat-1.95.6\lib\expat.h(36) : warning C4005: 'XML_UNICODE' : macro redefinition`

## tinyxml-2.4.3-stl-O1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download
- Archive SHA-256 (tinyxml_2_4_3.zip): `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`
- Source dir: `src\tinyxml-2.4.3\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O1 /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.3-stl-O1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.3-stl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download
- Archive SHA-256 (tinyxml_2_4_3.zip): `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`
- Source dir: `src\tinyxml-2.4.3\tinyxml`
- Defines: TIXML_USE_STL
- cl command: `cl /nologo /c /O2 /Ob1 /GS /EHsc /Gy /GF /MT /GR /D TIXML_USE_STL tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.3-stl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.3-nostl-O1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download
- Archive SHA-256 (tinyxml_2_4_3.zip): `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`
- Source dir: `src\tinyxml-2.4.3\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O1 /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.3-nostl-O1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.3-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download
- Archive SHA-256 (tinyxml_2_4_3.zip): `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`
- Source dir: `src\tinyxml-2.4.3\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.3-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.5.1-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.5.1/tinyxml_2_5_1.zip/download
- Archive SHA-256 (tinyxml_2_5_1.zip): `0d58e37ed4b986602ec805a4591de755e18c3a7e6ee622eec5a2006ff784c861`
- Source dir: `src\tinyxml-2.5.1\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.5.1-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.5.2-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.5.2/tinyxml_2_5_2.zip/download
- Archive SHA-256 (tinyxml_2_5_2.zip): `af2212dd7aca720acf16294917ae46fe5a7532dd6ef22d8f1ae0fed031c49582`
- Source dir: `src\tinyxml-2.5.2\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.5.2-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.0-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.0/tinyxml_2_4_0.zip/download
- Archive SHA-256 (tinyxml_2_4_0.zip): `d99ad9ee00580623bb9d3b159d4a5952ad6a5260901dc011a68067bb907951c2`
- Source dir: `src\tinyxml-2.4.0\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.0-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.1-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.1/tinyxml_2_4_1.zip/download
- Archive SHA-256 (tinyxml_2_4_1.zip): `40bd3bd351055eb242d3512328086d25d678d68ba2d445e356a8eafd8edbde2a`
- Source dir: `src\tinyxml-2.4.1\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.1-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.4.2-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.4.2/tinyxml_2_4_2.zip/download
- Archive SHA-256 (tinyxml_2_4_2.zip): `5309025b56b78369fa4e9513bd02644cac6d607d6e8e67727842013f0fe47519`
- Source dir: `src\tinyxml-2.4.2\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.4.2-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## tinyxml-2.5.3-nostl-O2Ob1.lib

- Status: built
- Source URL: https://sourceforge.net/projects/tinyxml/files/tinyxml/2.5.3/tinyxml_2_5_3.zip/download
- Archive SHA-256 (tinyxml_2_5_3.zip): `143590aa5930c1326315fb9fe3c0aab316a43751a44582dedd69331004b2c6a1`
- Source dir: `src\tinyxml-2.5.3\tinyxml`
- Defines: none
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`
- lib command: `lib /nologo /OUT:tinyxml-2.5.3-nostl-O2Ob1.lib tinyxml.obj tinystr.obj tinyxmlerror.obj tinyxmlparser.obj`
- Files (4): tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp
- Warnings/errors: none

## nxustream2-2.8.1-O2Ob1.lib

- Status: built (`python tools/third_party/build_nxustream.py` builds both variants)
- Source: NVIDIA PhysX SDK 2.8.1 (see `docs/toolchain.md` section 3); `<SDK>` = `C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1`; source dir `<SDK>\Tools\NxuStream2` (not copied into `third_party`)
- Defines: WIN32, NDEBUG (the exe has none of the source's assert() code). NxuStream has no other build switches: COLLADA import/export and the binary and XML streams are compiled unconditionally.
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /D WIN32 /D NDEBUG /I<SDK>\Tools\NxuStream2 /I<SDK>\SDKs\Physics\include /I<SDK>\SDKs\Foundation\include /I<SDK>\SDKs\Cooking\include /I<SDK>\SDKs\PhysXLoader\include /I<SDK>\SDKs\NxCharacter\include *.cpp` (compiler and CRT headers from `C:\toolchains\msvc8`; objects in `third_party\build\nxustream2`)
- lib command: `lib /nologo /OUT:nxustream2-2.8.1-O2Ob1.lib NXU_Asc2Bin.obj NXU_ColladaExport.obj NXU_ColladaImport.obj NXU_File.obj NXU_Geometry.obj NXU_GraphicsMesh.obj NXU_cooking.obj NXU_customcopy.obj NXU_helper.obj NXU_hull.obj NXU_PhysicsExport.obj NXU_PhysicsInstantiator.obj NXU_ScaledCopy.obj NXU_schema.obj NXU_SchemaStream.obj NXU_Streaming.obj NXU_string.obj NXU_tinystr.obj NXU_tinyxml.obj NXU_tinyxmlerror.obj NXU_tinyxmlparser.obj`
- Files (21): NXU_Asc2Bin.cpp, NXU_ColladaExport.cpp, NXU_ColladaImport.cpp, NXU_File.cpp, NXU_Geometry.cpp, NXU_GraphicsMesh.cpp, NXU_cooking.cpp, NXU_customcopy.cpp, NXU_helper.cpp, NXU_hull.cpp, NXU_PhysicsExport.cpp, NXU_PhysicsInstantiator.cpp, NXU_ScaledCopy.cpp, NXU_schema.cpp, NXU_SchemaStream.cpp, NXU_Streaming.cpp, NXU_string.cpp, NXU_tinystr.cpp, NXU_tinyxml.cpp, NXU_tinyxmlerror.cpp, NXU_tinyxmlparser.cpp. Nothing excluded; NXU_tinyxml* is NxuStream's own TinyXML copy.
- Warnings/errors: none
- Function symbols (`link /dump /symbols`, defined, type `()`): 5892 (4093 unique names)

## nxustream2-2.8.1-O2.lib

- Status: built (`python tools/third_party/build_nxustream.py` builds both variants)
- Source: NVIDIA PhysX SDK 2.8.1 (see `docs/toolchain.md` section 3); `<SDK>` = `C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1`; source dir `<SDK>\Tools\NxuStream2` (not copied into `third_party`)
- Defines: WIN32, NDEBUG (the exe has none of the source's assert() code). NxuStream has no other build switches: COLLADA import/export and the binary and XML streams are compiled unconditionally.
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D WIN32 /D NDEBUG /I<SDK>\Tools\NxuStream2 /I<SDK>\SDKs\Physics\include /I<SDK>\SDKs\Foundation\include /I<SDK>\SDKs\Cooking\include /I<SDK>\SDKs\PhysXLoader\include /I<SDK>\SDKs\NxCharacter\include *.cpp` (compiler and CRT headers from `C:\toolchains\msvc8`; objects in `third_party\build\nxustream2-O2`)
- lib command: `lib /nologo /OUT:nxustream2-2.8.1-O2.lib NXU_Asc2Bin.obj NXU_ColladaExport.obj NXU_ColladaImport.obj NXU_File.obj NXU_Geometry.obj NXU_GraphicsMesh.obj NXU_cooking.obj NXU_customcopy.obj NXU_helper.obj NXU_hull.obj NXU_PhysicsExport.obj NXU_PhysicsInstantiator.obj NXU_ScaledCopy.obj NXU_schema.obj NXU_SchemaStream.obj NXU_Streaming.obj NXU_string.obj NXU_tinystr.obj NXU_tinyxml.obj NXU_tinyxmlerror.obj NXU_tinyxmlparser.obj`
- Files (21): NXU_Asc2Bin.cpp, NXU_ColladaExport.cpp, NXU_ColladaImport.cpp, NXU_File.cpp, NXU_Geometry.cpp, NXU_GraphicsMesh.cpp, NXU_cooking.cpp, NXU_customcopy.cpp, NXU_helper.cpp, NXU_hull.cpp, NXU_PhysicsExport.cpp, NXU_PhysicsInstantiator.cpp, NXU_ScaledCopy.cpp, NXU_schema.cpp, NXU_SchemaStream.cpp, NXU_Streaming.cpp, NXU_string.cpp, NXU_tinystr.cpp, NXU_tinyxml.cpp, NXU_tinyxmlerror.cpp, NXU_tinyxmlparser.cpp. Nothing excluded; NXU_tinyxml* is NxuStream's own TinyXML copy.
- Warnings/errors: none
- Function symbols (`link /dump /symbols`, defined, type `()`): 5899 (4100 unique names)

## ezlcd-g15ping-O2Ob1.lib

- Status: built (`python tools/third_party/build_ezlcd.py` builds both variants with `/EHa`)
- Source: Logitech's "EZ LCD" wrapper (CEzLcd, CEzLcdPage, CLCD*) from the G-series LCD SDK, as vendored unmodified (files carry Logitech's copyright and 2005/2006 history; `StdAfx.h` makes `LCDUITRACE`/`LCDUIASSERT` no-ops) by GitHub repo `jakubsuchybio/Util-G15-ping`, commit `e11eff0a057989bc3ee0ddfe314a39168582eb64` (2013-09-04; the repo's first commit is 2013-07-13). Fetched by hand from `https://raw.githubusercontent.com/jakubsuchybio/Util-G15-ping/e11eff0a057989bc3ee0ddfe314a39168582eb64/{src/SDK,include/SDK}/...` into an empty `third_party\dl\ezlcd-g15ping`; the commit is the pin, per-file SHA-256 below. Nothing was executed; only the .cpp files are compiled. The SDK's own date is not stated; it has pages (added 2006-03-01) and no colour classes (LCDConnection, LCDGfxBase: SDK 3.x, 2010+), so it is the 2006-2009 monochrome SDK.
- Source dir: `third_party\dl\ezlcd-g15ping` (`src\*.cpp`, `src\LCDGUI\*.cpp`; headers in `include\` and `include\LCDGUI\`)
- Defines: WIN32, _WINDOWS, NDEBUG, UNICODE, _UNICODE. UNICODE because the game's strings are UTF-16 ("Logitech LCD" at 0x73199a); the rest is the SDK sample's Release project. No other define or include fix was needed beyond `/I include /I include\LCDGUI`.
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /D WIN32 /D _WINDOWS /D NDEBUG /D UNICODE /D _UNICODE /I<src>\include /I<src>\include\LCDGUI <all 14 .cpp>` (objects in `third_partyuild\ezlcd-g15ping`)
- lib command: `lib /nologo /OUT:ezlcd-g15ping-O2Ob1.lib EZ_LCD.obj EZ_LCD_Page.obj LCDAnimatedBitmap.obj LCDBase.obj LCDBitmap.obj LCDCollection.obj LCDGfx.obj LCDIcon.obj LCDManager.obj LCDOutput.obj LCDProgressBar.obj LCDScrollingText.obj LCDStreamingText.obj LCDText.obj`
- Files (14): EZ_LCD.cpp, EZ_LCD_Page.cpp, LCDAnimatedBitmap.cpp, LCDBase.cpp, LCDBitmap.cpp, LCDCollection.cpp, LCDGfx.cpp, LCDIcon.cpp, LCDManager.cpp, LCDOutput.cpp, LCDProgressBar.cpp, LCDScrollingText.cpp, LCDStreamingText.cpp, LCDText.cpp. Nothing excluded.
- Warnings/errors: none

## ezlcd-g15ping-O2.lib (exact match, linked)

- Status: built (`python tools/third_party/build_ezlcd.py` builds both variants with `/EHa`; `/O2 /EHa` matches 148 functions in `DAOrigins.exe` vs 125 for `/O2 /Ob1 /EHsc`, +23 functions / +2,925 B with 0 lost, matching `src/ThirdParty_LogitechLCD/*.cpp`'s `/EHa`)
- Source: Logitech's "EZ LCD" wrapper (CEzLcd, CEzLcdPage, CLCD*) from the G-series LCD SDK, as vendored unmodified (files carry Logitech's copyright and 2005/2006 history; `StdAfx.h` makes `LCDUITRACE`/`LCDUIASSERT` no-ops) by GitHub repo `jakubsuchybio/Util-G15-ping`, commit `e11eff0a057989bc3ee0ddfe314a39168582eb64` (2013-09-04; the repo's first commit is 2013-07-13). Fetched by hand from `https://raw.githubusercontent.com/jakubsuchybio/Util-G15-ping/e11eff0a057989bc3ee0ddfe314a39168582eb64/{src/SDK,include/SDK}/...` into an empty `third_party\dl\ezlcd-g15ping`; the commit is the pin, per-file SHA-256 below. Nothing was executed; only the .cpp files are compiled. The SDK's own date is not stated; it has pages (added 2006-03-01) and no colour classes (LCDConnection, LCDGfxBase: SDK 3.x, 2010+), so it is the 2006-2009 monochrome SDK.
- Source dir: `third_party\dl\ezlcd-g15ping` (`src\*.cpp`, `src\LCDGUI\*.cpp`; headers in `include\` and `include\LCDGUI\`)
- Defines: WIN32, _WINDOWS, NDEBUG, UNICODE, _UNICODE. UNICODE because the game's strings are UTF-16 ("Logitech LCD" at 0x73199a); the rest is the SDK sample's Release project. No other define or include fix was needed beyond `/I include /I include\LCDGUI`.
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D WIN32 /D _WINDOWS /D NDEBUG /D UNICODE /D _UNICODE /I<src>\include /I<src>\include\LCDGUI <all 14 .cpp>` (objects in `third_partyuild\ezlcd-g15ping-O2`)
- lib command: `lib /nologo /OUT:ezlcd-g15ping-O2.lib EZ_LCD.obj EZ_LCD_Page.obj LCDAnimatedBitmap.obj LCDBase.obj LCDBitmap.obj LCDCollection.obj LCDGfx.obj LCDIcon.obj LCDManager.obj LCDOutput.obj LCDProgressBar.obj LCDScrollingText.obj LCDStreamingText.obj LCDText.obj`
- Files (14): EZ_LCD.cpp, EZ_LCD_Page.cpp, LCDAnimatedBitmap.cpp, LCDBase.cpp, LCDBitmap.cpp, LCDCollection.cpp, LCDGfx.cpp, LCDIcon.cpp, LCDManager.cpp, LCDOutput.cpp, LCDProgressBar.cpp, LCDScrollingText.cpp, LCDStreamingText.cpp, LCDText.cpp. Nothing excluded.
- Warnings/errors: none

### ezlcd-g15ping source hashes (SHA-256)

- `1ec2aca9c58128f0bd8c9cd824089b6ceb2ffdda7fe8bfe27f1944cbb3c2663e` include/EZ_LCD.h
- `04480ad5eaefb6982a51e75d52ea4069561060891c4212e5215057ec49cce7dc` include/EZ_LCD_Defines.h
- `f8fb99f52d8682957a7faabab8919611db51e96647b3df8ede6d0c2a1f929ad0` include/EZ_LCD_Page.h
- `12c25c80698f001b93be13160c2ca49033ba090025b40f9dfc882d3abb2fd4b8` include/LCDGUI/LCDAnimatedBitmap.h
- `b7a12879f0b8b50ddc42462ae0f5cf20aa3843b69b4d80f8341a5b7018e59dd3` include/LCDGUI/LCDBase.h
- `7257bf802c632b344d704ff562df9b25ab118acd717c08e57759b5fd4751626b` include/LCDGUI/LCDBitmap.h
- `151cde0db0c689e27335a271835b6a77694347048f3c68f78d9614653ad48572` include/LCDGUI/LCDCollection.h
- `dfcbea3c861b53c1527491d538fdfc08251c52cc79cc6156547bc5e257257382` include/LCDGUI/LCDGfx.h
- `50b0998bc9e753e04dd4134af1e648a97fadc23861a4fe0f0fa8c53654777d36` include/LCDGUI/LCDIcon.h
- `c262b07b99ad560b72601a614d9323eed8c72005d2feb2a62a2c4c042fc2faba` include/LCDGUI/LCDManager.h
- `bf18a06e5c98dee25e5ae7abfe13143fa2ac9234c8a3256ce05054d28110d0da` include/LCDGUI/LCDOutput.h
- `e9277ca394c63b78d76793b2bd2ca816b6125a0885a8baae979ff3c6a27ec343` include/LCDGUI/LCDProgressBar.h
- `733d0325753115dc205083f4e57d52d1b04c261376b8336a6b3b929d351233e5` include/LCDGUI/LCDScrollingText.h
- `b651aa0a24a8914d231765a9c02f03b752fde73e7eef3adf12affe157f63d8b8` include/LCDGUI/LCDStreamingText.h
- `cc86063f014b40588c1f6a28e05b32602843863a56d129a6275d3600ed355f91` include/LCDGUI/LCDText.h
- `f90761a849e81c919155d41f749289834084778ff370cad7ecd81d52c076998a` include/StdAfx.h
- `e1ccad8c05fd8b5c82dc3a86712dfedb35340687031c665961313b71f4c3962a` include/lglcd.h
- `66f42fdfa21d6be684c34117fd1efb0d6d5fb78539744faedf1f48671194b189` src/EZ_LCD.cpp
- `999aeb2558b71a965f375909c937b29c79766b932029b71510d5fad20d02cbe1` src/EZ_LCD_Page.cpp
- `3dc89d368899fcbe4f50691295d8fd4327326604df8dcae4eacadb4b36bd0a04` src/LCDGUI/LCDAnimatedBitmap.cpp
- `5d2c897005387a2092e21d0013cd96bc8a838ec274b5876f3d80150706771a9f` src/LCDGUI/LCDBase.cpp
- `c8241806886e53b62ee6725a8c79421aa4e13cff9d5c066bc7d1e4b11256878c` src/LCDGUI/LCDBitmap.cpp
- `93c818f622423764abb15db3380a86ee8d64c0071e9fe189b684f0c8fa539b33` src/LCDGUI/LCDCollection.cpp
- `6e6e5ea94e378f7c2b14aacb37e952479dafaccdd7d79f3cbedcbf6d275efacd` src/LCDGUI/LCDGfx.cpp
- `a2d6d3aac6c58a8379bcce6bf3d3a7ec8f9b4840c0e634bd8952e4a88efa1bee` src/LCDGUI/LCDIcon.cpp
- `d946c94c153fe1840d824c30d9ba46a84a02fff0621262fb24da547221ee0609` src/LCDGUI/LCDManager.cpp
- `397795ffbf63e3fee34abb970c1972fba22ade5b7b11b0e522f37672082cbece` src/LCDGUI/LCDOutput.cpp
- `da21945707f9c909a03b47af810564786356eb945e64895730f948083f4615a6` src/LCDGUI/LCDProgressBar.cpp
- `de3a3ba88e5e1fcedc6088d2536a72813cc9e9c3d1b7ca7f9cedee7f03c5b90d` src/LCDGUI/LCDScrollingText.cpp
- `18bedad74035ab7b75b0b03d8939c16c9da9d9a280b9800c91933bb04371afcc` src/LCDGUI/LCDStreamingText.cpp
- `a35e60f503ad06e9341c2e651e26e70c66c77ab963e56263bdc53416a3f85c8f` src/LCDGUI/LCDText.cpp

Notes: other public copies exist. `SWG-Source/client-tools` lcdui_src is modified (LCDUIASSERT/TRACE, a lcdui.cpp project, no lglcd.h). Torstein-Eide/g15utilities, the Source SDK 2007 `utils/g15` and Zandronum have the older SDK without EZ_LCD_Page.cpp. whatpulse, minilyrics and League-of-Legends-Helper have the 2010+ colour SDK. The Second Life wiki page (LogitechLCD) has no working links to its zips, live or in the 2009 web.archive.org copy. The game's RTTI has no CLCDIcon, CLCDProgressBar, CLCDScrollingText or CLCDAnimatedBitmap, so the game linked only part of what we build. Rough check: of 198 relocation-free COMDAT functions in the O2Ob1 objects, 136 appear byte for byte exactly once in the exe, e.g. CLCDBase::SetOrigin(int,int) at 0x899720, SetSize(int,int) 0x899760, SetLogicalOrigin(POINT&) 0x899790, CLCDManager::HasExpired 0x899600, CLCDOutput::HandleErrorFromAPI 0x898660 (unnamed in the address library, ids 24442-24484). Small ones may match by chance; the address library's matcher is the real test.

## Notes

- expat: xmltok_impl.c and xmltok_ns.c are #included by xmltok.c in all three versions, so only xmlparse.c, xmlrole.c, xmltok.c are compiled. The 1.95.8/2.0.1 sourceforge files carry a "RENAMED-VULNERABLE" suffix in the file name but are the original release tarballs (2.0.1 hash matches the published one).
- libjpeg: jconfig.h is a copy of jconfig.vc in `build\_jconfig_nobs` / `_jconfig_ansi`; the lib includes all library .c files (jc*, jd*, jfdct*, jidct*, jquant*, jutils, jerror, jmemmgr, jcomapi) plus jmemnobs.c or jmemansi.c. cjpeg/djpeg/jpegtran/cdjpeg are excluded.
- zlib: gz* layer excluded (gzio.c, infback.c not built).
- tinyxml: "-stl" builds define TIXML_USE_STL; both 2.4.3 and 2.3.4 were obtained. Files: tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp.
- expat 1.95.7, 1.95.6, 1.95.5 (-wchar-dtd-ns): built like 1.95.8 -dtd-ns, with COMPILED_FROM_DSP. Each version's own lib/winconfig.h already defines XML_NS 1 and XML_DTD 1, so no manual /D XML_DTD /D XML_NS was needed. 1.95.6 was served under a RENAMED-VULNERABLE file name (URL in its entry).
- Optimisation variants (-O1, -O2Ob1): the `/O2 /Oy` pair of the base flags is replaced by `/O1` or by `/O2 /Ob1` (see each cl command). Built for expat 1.95.7 and 1.95.6 (-wchar-dtd-ns) and TinyXML 2.4.3 (stl and nostl). Exception: the TinyXML 2.4.0/2.4.1/2.4.2/2.5.1/2.5.2/2.5.3 -nostl-O2Ob1 builds use `/O2 /Ob1 /Oy` (Oy kept explicitly).
- TinyXML 2.5.0 does not exist on SourceForge.

## Toolchain updates and SDKs

The compiler, the CRT security update the game was built against, and the PhysX SDK, with exact versions, download
links, hashes and unpacking steps: see `docs/toolchain.md`.
