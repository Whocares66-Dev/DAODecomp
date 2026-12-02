# The rest of the image besides .rdata/.data contents: .text, imports, resources, TLS, load config, debug, entry (2026-12-02)

Claude Opus 5.5, branch claude/other-exe. Measured on the measuring link of 2026-12-02 01:31 (build/link/plain, master
4340124c82: 2,784 objects, 24,592 annotated functions identical), copied to build/exe/snap so the numbers hold still.
The address library changed during the day; reruns move the counts by a few functions.

Tools (new; outputs in build/, ignored):

    python tools/link/code_coverage.py [--link-dir build/link/plain]   # .text: every non-annotated function + the byte picture
    python tools/link/pe_compare.py    [--link-dir build/link/plain]   # headers, imports, exports, TLS, load config, debug, entry
    python tools/rsrc_extract.py        # .rsrc -> build/rsrc/DAOrigins.rc + icons.res; rc.exe, cvtres, link; UpdateResource; compare

Shared code: `linklib.Comparer.compare` was split into the name lookup and `compare_at(our address, exe address, size)`
(same rule; measure_link's 24,592/4/1 re-checked unchanged); `measure_link.compared_size` is the size rule both use;
`linklib.alias_table` now lists an ambiguous name's candidates.

## 1. .text

Method (tools/link/code_coverage.py). Every code symbol in measure.map that is not an annotated function (101,553
addresses) is paired with exe addresses from: the learned bindings of all objects (manifest.json `learned`), the address
library by name (`linklib.alias_table`; an ambiguous name's candidates each compared, kept only where identical), and
propagation from identical pairs (absolute operands and call targets paired position by position; an `__ehhandler$`
stub's FuncInfo pairs unwind funclets and catch blocks; our template vftables pair their slots), pieces that run on into
the next one (assembler CRT), and finally by references (an exe function with no counterpart whose absolute operands and
call targets equal ours mapped to the exe). Each pair is compared with `Comparer.compare_at` (same masking as
measure_link), our size = up to our next symbol, int3 trimmed, and the exe's function must end there too.

The exe's .text, byte by byte (7,177,898 B):

| | bytes | % |
|---|---:|---:|
| identical, annotated (compared size) | 5,198,664 | 72.43 |
| identical, other functions | 1,271,090 | 17.71 |
| NONMATCHING (equivalent) | 6,723 | 0.09 |
| differs, annotated | 3,460 | 0.05 |
| differs, other | 118,173 | 1.65 |
| exe functions with no counterpart in our image | 294,445 | 4.10 |
| int3/nop padding | 278,218 | 3.88 |
| unattributed | 7,125 | 0.10 |

**Identical: 6,469,754 B = 90.1%.** Switch tables: 21,320 B, all inside function extents (20,372 B in identical
functions). The brief's 66.6% annotated is Ghidra's first ranges (4,781,277 B); with all ranges 5,173,713 B; the
compiled sizes add the trailing switch tables.

Our side: 101,553 non-annotated code addresses: 53,528 identical, 3,406 differ, 44,619 have no exe address. Our .text is
10,135,754 B (/OPT:NOREF keeps every COMDAT; /OPT:NOICF keeps what the exe folded: our 2,424,802 identical "other" bytes
cover 1,271,090 exe bytes). Of the 1,380,009 B with no exe address, 826 KB are template instances, 251 KB other C++
functions, 133 KB NXU library members, 85 KB CRT members: mostly code the exe's /OPT:REF dropped.

By kind (ours: identical / differs / no exe address): EH funclets 25,100/48/583; EH handler stubs 8,560/0/539; deleting
destructors 2,776/178/627; template instances 11,440/2,409/31,641; other C++ 1,628/536/8,045; initializers/atexit
460/3/101; vcall/adjustor thunks 57/11/50. Pairs came from: learned bindings 582,594 exe bytes, address library by name
326,648, ambiguous names decided by the bytes 42,541, operands 293,770, EH tables/vftables 252,578, adjacency 11,147,
references 5,520.

Differing non-annotated functions: is another object's copy the exe's? Template instances 91 yes, 1,198 several copies
none the exe's, 1,120 one definition; deleting destructors 41/59/78; other C++ 17/244/275. So link order (which object's
COMDAT copy wins) explains about 150; the rest are real codegen differences (register choice, `push ecx` vs `push ebx`
470, the first instruction differs: a different stack frame or an inlined destructor, `jmp` tail calls where the exe has
a body).

The exe's functions by kind (first byte identical / differs / no counterpart):

| kind | identical | differs | none |
|---|---:|---:|---:|
| annotated | 24,592 | 1 (+4 NONMATCHING) | 0 |
| unnamed (Ghidra FUN_, mostly funclets/thunks) | 21,740 | 23 | 166 |
| ThirdParty:STL | 3,563 | 274 | 1,516 |
| compiler-generated (named) | 1,547 | 46 | 20 |
| ThirdParty:PhysX (NXU) | 1,152 | 7 | 25 |
| ThirdParty:CRT | 922 | 22 | 6 |
| Compiler:AtexitDtors | 276 | 1 | 564 |
| Compiler:DynamicInit | 12 | 0 | 699 |
| ThirdParty:FaceFX | 401 | 5 | 4 |
| ThirdParty:libjpeg | 273 | 0 | 6 |
| ThirdParty:Scaleform | 231 | 15 | 22 |
| ThirdParty:expat | 230 | 2 | 0 |
| Linker:ImportThunk | 198 | 1 | 22 |
| ThirdParty:LogitechLCD (ezlcd) | 120 | 4 | 0 |
| ThirdParty:TinyXML | 111 | 3 | 0 |
| ThirdParty:zlib | 14 | 0 | 32 |
| ThirdParty:NVAPI | 0 | 0 | 7 |

Prebuilt libraries and CRT (exe functions not annotated): CRT 922 of 950 identical (docs/toolchain.md counted 511 by
name; the rest come in through the pairing); libjpeg 273/279, expat 230/232, TinyXML 111/114, ezlcd 120/124, NXU
1,152/1,184, zlib 14/46. What differs:
- zlib: the deflate side (compress2, uncompress, deflate, longest_match ..., 32 functions, 12,757 B) is not linked:
  src/Network/CNetLayer.cpp declares `compress2`/`uncompress` itself as C++ functions, the mangled names are bound to
  the exe's addresses, and zlib.lib's members are never pulled. `_zcalloc` differs (`add eax, eax`: the game's zcalloc).
- libjpeg: the transcoding functions (jctrans: jpeg_write_coefficients, jpeg_copy_critical_parameters, 6) the same way:
  src/ThirdParty_Scaleform/GFx_block_00908000_3.cpp declares `jpeg_write_coefficients` as a C++ function. `_update_box`
  differs in one compare's operand order.
- expat: `doContent`, `doProlog` differ in register allocation deep inside (instruction 518 of 1135; a jump distance).
- TinyXML (global and NXU's copy) pair to the exe's one TinyXML at 0x004B5xxx, whose TiXmlNode members sit 8 bytes lower
  (0x18 vs 0x20): the game's TinyXML is another version or build (TIXML_USE_STL / no location fields).
- ezlcd: CEzLcd members 0x18 bytes apart (0x2E4 vs 0x2CC): another version of the EZ LCD wrapper.
- CRT: `_invoke_watson`, `_invalid_parameter`, `ArrayUnwindFilter`, `__snwprintf_l` differ at the start; 39 in all.
- NVAPI (7), DirtySDK (2), ATL (1): no library linked for them.

Exe functions with no counterpart (294,445 B): STL template instances 206 KB (1,653 functions; e.g.
`std::_Sort<Renderer::FrameBufferEffect**,int>` whose caller calls a declaration with stand-in arguments, so nothing
instantiates the body and the call is bound to the exe's address); dynamic initializers 23 KB (699) and atexit
destructors 6 KB (565): the globals they construct are not defined with initializers in our sources (our image has 87
`??__E` initializers); engine template instances 22 KB (98); zlib 12.8 KB; named engine functions 10.7 KB (165, mostly
`Stub::` ICF folds and thunks such as `ECMemory::PushPoolId`, a `jmp`); EH funclets of non-identical parents 1.6 KB.

## 2. Imports

| | exe | ours |
|---|---|---|
| DLLs | 23 | 21 (missing NETAPI32.dll, PSAPI.DLL) |
| IAT | 2,064 B at .rdata start | 1,968 B at .rdata start |
| IAT DLL order | by name | the same rule (same order for the 21) |
| descriptor order | WINMM NETAPI32 VERSION KERNEL32 USER32 GDI32 ADVAPI32 SHELL32 PSAPI fmod_event fmodex DINPUT8 d3dx9_36 d3d9 WS2_32 NxCharacter NxCooking PhysXLoader SpeedTreeRT binkw32 umbra ole32 OLEAUT32 | fmod_event fmodex SpeedTreeRT binkw32 umbra KERNEL32 ... (our link line order) |
| by ordinal | WS2_32 27, OLEAUT32 4 | the same |
| hints | | differ for 384 of 442 common imports |
| function order in a DLL | | same place for 27 of 442 |

Causes:
- Missing (51 imports): 30 because our code calls the exe's import thunk (Linker:ImportThunk) as a bound exe address, so
  the link never pulls the import (umbra 20, SpeedTreeRT 6, Netbios, GetProcessMemoryInfo, D3DXMatrixLookAtLH,
  FMOD_Memory_GetStats); 17 are a naming difference: binkw32 (15) and `FMOD_EventSystem_Create`/`FMOD_Memory_Initialize`
  are imported by the exe as `_BinkDoFrame@4`, ours as `BinkDoFrame@4`: `linklib.import_libs` drops the underscore and
  VC8's lib /def then writes name type NOPREFIX (tested: no .def spelling gives `_X@n` with name type NAME); 3 nothing of
  ours references (GetPrivateProfileStringW, WritePrivateProfileStringW, `CSpeedTreeRT::operator delete`); 1 umbra
  function referenced but bound away.
- Extra (12, besides the 17 naming twins): GDI32 CreatePen/TextOutW/MoveToEx/LineTo/SetPixel, USER32 FrameRect/DrawIconEx, KERNEL32
  GetDateFormatA/GetTimeFormatA/SetConsoleCtrlHandler/SetCurrentDirectoryA/FatalAppExitA: library members (CRT, ezlcd)
  that /OPT:NOREF keeps; with /OPT:REF the exe dropped them and their imports.
- Hints: our Windows import libraries are the Vista SDK's (6.1, Feb 2007); the exe's are older (QueryPerformanceCounter
  hint 675 vs 852, SetViewportOrgEx 575 vs 656), most likely the Platform SDK that shipped with Visual Studio 2005. Our
  exe-derived import libraries (fmod, SpeedTree, bink, umbra) carry no hints at all.
- Descriptor order is the order the linker first meets each DLL: the original link line's library order (winmm,
  netapi32, version first; ole32, oleaut32 last). Order inside a DLL is the order references are met (object order).

## 3. Resources

tools/rsrc_extract.py writes all 23 resources (4 bitmaps, 15 icon images, 2 icon groups, version, manifest; all English
US) to build/rsrc/res/, a UTF-16 DAOrigins.rc (bitmaps as .bmp, the version as a VERSIONINFO block decompiled from the
bytes, the manifest raw) and icons.res (rc.exe cannot number icon images as the exe does: group 106 uses images 1-4 and
6-15, group 109 image 5, and it reads a numeric type 3 or 14 as an icon file). rc.exe 6.0.5724 (Vista SDK; installed for
this into C:\toolchains\msvc8\SDK\Bin from the SDK ISO's WinSDKWin32Tools-x86 package, rc.exe sha256 f6a35df7...,
rcdll.dll 73b27c15...) and cvtres 8.00.50727.762, then link /DLL /NOENTRY.

- rc + cvtres + link: 23 of 23 resources with identical data, same tree order; the section differs: 1,156,296 vs
  1,156,268 B, directory tables version 0.0 vs the exe's 4.0, data-entry code page 0 vs 1252, data aligned to 8 vs 4.
- The same compiled .res written with the Windows UpdateResource API (delete existing, then each resource): **.rsrc
  identical, 1,156,268 B, 0 bytes differ** (data-entry RVAs moved by the section distance). The game's resources were
  written after the link by UpdateResource (code page = the build machine's ANSI code page, 1252).

## 4. TLS, load config, debug directory, entry point, headers, exports

- Entry point: exe 0x008E3024 `_WinMainCRTStartup` (libcmt wincrt0.obj); ours the same function, identical.
- TLS: one TLS variable, `g_poolTls` (src/Core/ECMemory.cpp) at offset 8, 0x84 B, used by three ECMemory functions. The
  exe's template is 141 B (section 142), ours 140 B (141): the exe has one more byte at 0x8C that no exe code reads (a
  1-byte TLS contribution of some other object or library). All zero, no callbacks, no zero fill.
- Load config (0x48 B, from libcmt loadcfg.obj): the exe has ProcessAffinityMask 3, SEHandlerTable 0 and
  SEHandlerCount 4; ours 0, a 9,380-entry SafeSEH table (.rdata$sxdata, 37,520 B). The exe was linked without a SafeSEH
  table (/SAFESEH:NO); the affinity mask 3 is not something link.exe writes (a post-link setting, as by `imagecfg -a`);
  count 4 unexplained. SecurityCookie points at `__security_cookie` in both (address follows layout).
- Debug directory: the exe has one CodeView RSDS record (0x78 B in .rdata at 0x00B5A160) naming the original build's
  `...\build\bin_Ship\DragonAge.pdb` (age 1, a GUID); ours none (no /DEBUG). The GUID cannot be reproduced; the record's
  bytes are metadata inside .rdata.
- Headers: exe LARGE_ADDRESS_AWARE with relocations (.reloc 532,642 B); ours RELOCS_STRIPPED, not large-address-aware.
  The other optional-header fields agree (linker 8.0, subsystem 4.0 windows, stack/heap 1 MB/4 KB). The exe also has a
  security directory (an Authenticode signature, 5,984 B, after the sections).
- Exports: the exe's export directory names the module DragonAge.exe (the link's /OUT; the pdb is DragonAge.pdb), 153
  names; ours measure.exe, 148. Missing: `GFxLoader::~GFxLoader`, `GAcquireInterface::CanAcquire/TryAcquire/
  TryAcquireCancel/TryAcquireCommit`, `GWaitable::IsSignaled`; extra `Graphics::GraphicsCapabilitiesDriver` ctor.

## Fix list

1. Link flags for the final link: /OPT:REF,ICF (the exe folds and drops; NOREF/NOICF is the measurement's choice),
   /LARGEADDRESSAWARE, /FIXED:NO (relocations), /SAFESEH:NO (no handler table; frees 37,520 B of .rdata), /DEBUG with
   the pdb named DragonAge.pdb (the RSDS record's bytes), /OUT:DragonAge.exe (export module name).
2. Library order on the link line = the exe's descriptor order: winmm, netapi32, version, kernel32, user32, gdi32,
   advapi32, shell32, psapi, fmod_event, fmodex, dinput8, d3dx9, d3d9, ws2_32, NxCharacter, NxCooking, PhysXLoader,
   SpeedTreeRT, binkw32, umbra, ole32, oleaut32; add netapi32.lib and psapi.lib to SYSLIBS.
3. measure_link binding: do not bind a reference to an exe import thunk (Linker:ImportThunk) address; leave it to the
   import library, so the import and its thunk are produced (30 missing imports, 22 thunks).
4. linklib.import_libs: write stdcall C imports whose exe name starts with `_` (binkw32, FMOD create/memory functions)
   as short import objects with name type NAME, not through lib /def (17 imports).
5. Windows import libraries with the exe's hints: find the SDK (likely the VS2005 Platform SDK) whose kernel32.lib gives
   QueryPerformanceCounter hint 675; the exe-derived import libraries need the vendors' real .lib files for hints.
6. Sources declaring library C functions themselves: CNetLayer.cpp (compress2/uncompress), GFx_block_00908000_3.cpp
   (jpeg_write_coefficients): include the library headers (extern "C") so zlib's deflate side (32 functions) and
   libjpeg's jctrans (6) come from the libraries.
7. STL/engine template instances the exe has and our objects never instantiate (1,516 + 72 functions, 228 KB): callers
   use stand-in declarations; give them the real templates.
8. Dynamic initializers and atexit destructors (699 + 564, 29 KB): define those globals with their constructors in the
   owning translation units.
9. Third-party versions: the game's TinyXML (TiXmlNode 8 bytes smaller) and EZ LCD wrapper (CEzLcd fields 0x18 apart)
   are other versions than third_party/'s; expat doContent/doProlog differ in codegen (flags or version); CRT 39
   functions differ (`_invoke_watson` family). NVAPI, DirtySDK and ATL have no library.
10. COMDAT copies: ~150 differing shared functions are identical in another object; with the original file order the
    link picks the exe's copy. The other ~3,200 differing non-annotated functions need source work (headers, inlining).
11. Resources: build with rc.exe into a .res, then after the link write them with UpdateResource (delete existing):
    reproduces .rsrc byte for byte. rc.exe goes into docs/toolchain.md (Vista SDK ISO, WinSDKWin32Tools-x86).
12. TLS: find the exe's one extra TLS byte; load config: ProcessAffinityMask 3 must be set after the link.
13. Exports: the 6 missing GFx exports and the extra GraphicsCapabilitiesDriver ctor export.
