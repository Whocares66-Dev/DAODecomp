# Third-party libraries built with VC++ 2005 SP1 (cl 14.00.50727.762)

Base flags: `/nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR`. Each .lib is built with `lib /nologo /OUT:<name>.lib *.obj` (objects listed in compile order).
INCLUDE=VC\INCLUDE;SDK\Include, LIB=VC\LIB;SDK\Lib from C:/toolchains/msvc8. Archives are in `dl/`, extracted sources in `src/<lib>-<ver>/`, objects in `build/<lib>/`. Build driver: `scripts/build.py` (nothing shipped in the archives was executed).

All builds succeeded. Source files are given relative to the extracted source dir (src\...).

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

## expat-1.95.7-wchar-dtd-ns-O2Ob1.lib

- Status: built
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
- Defines: WIN32. NxuStream has no build switches: COLLADA import/export and the binary and XML streams are compiled unconditionally.
- cl command: `cl /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /D WIN32 /I<SDK>\Tools\NxuStream2 /I<SDK>\SDKs\Physics\include /I<SDK>\SDKs\Foundation\include /I<SDK>\SDKs\Cooking\include /I<SDK>\SDKs\PhysXLoader\include /I<SDK>\SDKs\NxCharacter\include *.cpp` (compiler and CRT headers from `C:\toolchains\msvc8`; objects in `third_party\build\nxustream2`)
- lib command: `lib /nologo /OUT:nxustream2-2.8.1-O2Ob1.lib NXU_Asc2Bin.obj NXU_ColladaExport.obj NXU_ColladaImport.obj NXU_File.obj NXU_Geometry.obj NXU_GraphicsMesh.obj NXU_cooking.obj NXU_customcopy.obj NXU_helper.obj NXU_hull.obj NXU_PhysicsExport.obj NXU_PhysicsInstantiator.obj NXU_ScaledCopy.obj NXU_schema.obj NXU_SchemaStream.obj NXU_Streaming.obj NXU_string.obj NXU_tinystr.obj NXU_tinyxml.obj NXU_tinyxmlerror.obj NXU_tinyxmlparser.obj`
- Files (21): NXU_Asc2Bin.cpp, NXU_ColladaExport.cpp, NXU_ColladaImport.cpp, NXU_File.cpp, NXU_Geometry.cpp, NXU_GraphicsMesh.cpp, NXU_cooking.cpp, NXU_customcopy.cpp, NXU_helper.cpp, NXU_hull.cpp, NXU_PhysicsExport.cpp, NXU_PhysicsInstantiator.cpp, NXU_ScaledCopy.cpp, NXU_schema.cpp, NXU_SchemaStream.cpp, NXU_Streaming.cpp, NXU_string.cpp, NXU_tinystr.cpp, NXU_tinyxml.cpp, NXU_tinyxmlerror.cpp, NXU_tinyxmlparser.cpp. Nothing excluded; NXU_tinyxml* is NxuStream's own TinyXML copy.
- Warnings/errors: none
- Function symbols (`link /dump /symbols`, defined, type `()`): 5892 (4093 unique names)

## nxustream2-2.8.1-O2.lib

- Status: built (`python tools/third_party/build_nxustream.py` builds both variants)
- Source: NVIDIA PhysX SDK 2.8.1 (see `docs/toolchain.md` section 3); `<SDK>` = `C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1`; source dir `<SDK>\Tools\NxuStream2` (not copied into `third_party`)
- Defines: WIN32. NxuStream has no build switches: COLLADA import/export and the binary and XML streams are compiled unconditionally.
- cl command: `cl /nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR /D WIN32 /I<SDK>\Tools\NxuStream2 /I<SDK>\SDKs\Physics\include /I<SDK>\SDKs\Foundation\include /I<SDK>\SDKs\Cooking\include /I<SDK>\SDKs\PhysXLoader\include /I<SDK>\SDKs\NxCharacter\include *.cpp` (compiler and CRT headers from `C:\toolchains\msvc8`; objects in `third_party\build\nxustream2-O2`)
- lib command: `lib /nologo /OUT:nxustream2-2.8.1-O2.lib NXU_Asc2Bin.obj NXU_ColladaExport.obj NXU_ColladaImport.obj NXU_File.obj NXU_Geometry.obj NXU_GraphicsMesh.obj NXU_cooking.obj NXU_customcopy.obj NXU_helper.obj NXU_hull.obj NXU_PhysicsExport.obj NXU_PhysicsInstantiator.obj NXU_ScaledCopy.obj NXU_schema.obj NXU_SchemaStream.obj NXU_Streaming.obj NXU_string.obj NXU_tinystr.obj NXU_tinyxml.obj NXU_tinyxmlerror.obj NXU_tinyxmlparser.obj`
- Files (21): NXU_Asc2Bin.cpp, NXU_ColladaExport.cpp, NXU_ColladaImport.cpp, NXU_File.cpp, NXU_Geometry.cpp, NXU_GraphicsMesh.cpp, NXU_cooking.cpp, NXU_customcopy.cpp, NXU_helper.cpp, NXU_hull.cpp, NXU_PhysicsExport.cpp, NXU_PhysicsInstantiator.cpp, NXU_ScaledCopy.cpp, NXU_schema.cpp, NXU_SchemaStream.cpp, NXU_Streaming.cpp, NXU_string.cpp, NXU_tinystr.cpp, NXU_tinyxml.cpp, NXU_tinyxmlerror.cpp, NXU_tinyxmlparser.cpp. Nothing excluded; NXU_tinyxml* is NxuStream's own TinyXML copy.
- Warnings/errors: none
- Function symbols (`link /dump /symbols`, defined, type `()`): 5899 (4100 unique names)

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
