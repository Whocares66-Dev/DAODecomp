# What the game was built with, and how to get it

Everything here is free to download from the vendor's own server. Nothing has to be installed: each package is
unpacked into a folder and used from there. Nothing in this list goes into git. It all lives under `C:\toolchains`
(the paths below), and the tools find it there (`DAO_MSVC8_ROOT` overrides the compiler's location).

Checked 2026-11-19: every URL below answered, and every hash below is the file we downloaded.

## 1. The compiler: Visual C++ 2005 SP1

| | |
|---|---|
| Version | `cl` 14.00.50727.762 (VC++ 2005 SP1), `link` and `lib` 8.00.50727.762 |
| Comes from | Windows SDK for Windows Vista Update, February 2007 (SDK 6.1.6000.16384.10): the last free package with the VC 2005 SP1 command-line compiler |
| Download | https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso |
| File | ISO image, 1,237,436,416 bytes |
| SHA-1 | `5d28463daaa755450d697c850dd622d1f8b580ae` |
| SHA-256 | `f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea` |
| Goes to | `C:\toolchains\msvc8\VC` and `C:\toolchains\msvc8\SDK` |

Unpacking:
1. Open the ISO (or `7z x` it). Only two of its installers are needed, both in `Setup\`:
   - `WinSDKCompiler-x86.msi` holds the compiler, linker, CRT headers and libraries;
   - `WinSDKBuild-x86.msi` holds the Windows headers and import libraries.
2. Make an administrative image of each. This copies files out without installing anything:
   `msiexec /a Setup\WinSDKCompiler-x86.msi /qn TARGETDIR=C:\toolchains\dl\x\WinSDKCompiler-x86.msi`
   and the same for `WinSDKBuild-x86.msi`.
3. Copy `WinSDKCompiler-x86.msi\VC` to `C:\toolchains\msvc8\VC`. Copy the `Include` and `Lib` folders from
   `WinSDKBuild-x86.msi` into `C:\toolchains\msvc8\SDK`.
4. The compiler needs the Visual C++ 2005 x86 runtime: `winget install Microsoft.VCRedist.2005.x86`.
5. Check: `C:\toolchains\msvc8\VC\Bin\cl.exe` prints `Version 14.00.50727.762 for 80x86`.

About the game: the GOG and Steam executables strip the Rich header, but the EA executable preserves it (`linker 8.0`; `904` `Utc1400_CPP` + `295` `Utc1400_C` + `66` VS2005 + `20` MASM 8.0 objects at build `50727`, plus `1` VC7.1 C / `3` MASM 7.1 / `27` Implib 7.1 at build `4035` from the DirectX 9 SDK and `3` VS2005 pre-RTM objects at `50327`; zero VC6 or VC9 entries). The only VC8 compiler entries are plain C (`0x6d`) and C++ (`0x6e`): every unit was compiled one file at a time, with no whole-program (`/GL`) objects. Our default engine flags are `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR`. Why each flag: `CLAUDE.md`, "Toolchain".

### 1a. The RTM compiler (14.00.50727.42) for prebuilt middleware

DirtySDK and AMDMultiGPU were compiled with VC8 RTM, not SP1. Setup, the evidence, and the `// TOOLCHAIN: rtm` per-file
line are in `BUILD.md` §2.1a; the per-library compiler is in `BUILD.md` §3.

## 2. The C/C++ runtime: VC 2005 SP1 plus the ATL security update (KB971090)

The game's static runtime (`libcmt.lib`, `libcpmt.lib`) is not the one that shipped with SP1. It is the one from the
July 2009 security update, or a later one.

| | |
|---|---|
| Version | 8.0.50727.4053 |
| Update | "Visual Studio 2005 Service Pack 1 ATL Security Update", KB971090, bulletin MS09-035 |
| Download page | https://www.microsoft.com/download/details.aspx?id=25287 |
| Download | https://download.microsoft.com/download/d/2/3/d23f9f62-3dee-4ec0-b3b9-d64e9f573d1f/VS80sp1-KB971090-X86-INTL.exe |
| File | 261,194,672 bytes |
| SHA-256 | `38494dccecaa3fec1fd7b1cd9b93df5f77bee7305971513364e8fcf9339d3618` |
| Goes to | `C:\toolchains\msvc8-kb971090\VC\LIB` (`libcmt.lib`, `libcpmt.lib`, `oldnames.lib`, `RunTmChk.lib`) |

Unpacking (do not run the exe; it wants an installed Visual Studio):
1. `7z x VS80sp1-KB971090-X86-INTL.exe` gives `VS80sp1-KB971090-X86-INTL.msp`.
2. `7z x` the `.msp`. Its one large stream, `PCW_CAB_VS_10837`, is a cabinet.
3. `7z x PCW_CAB_VS_10837` gives 881 files with names like `FL_libcmt_lib_74330_____X86.3643236F_...`.
4. Each library is there three times: x86, x64 and IA64. The x86 copy is the one with no number after `_lib`:
   `FL_libcmt_lib_____X86.3643236F_FC70_11D3_A536_0090278A1BB8`. Its object members have machine type 0x14C.
   Rename it `libcmt.lib`, and do the same for `libcpmt`, `oldnames` and `RunTmChk`.
5. These are complete libraries, not patch deltas.

Results:
- 511 of the game's functions match these libraries byte for byte. The SP1 libraries match 484.
- Every function the SP1 libraries match, these match too.
- 27 functions match only these, all stdio internals: `_ftell_nolock`, `_fgetwc_nolock`, `_flsbuf`, `_filbuf`,
  `_read_nolock`, `_write_nolock`, `_lseek_nolock`, `__initstdio` and others.
- So when we link the whole game, the CRT comes from this folder, not from `C:\toolchains\msvc8\VC\LIB`.

Also tried: the later MFC security update, **KB2538218** (8.0.50727.6195, MS11-025, June 2011):
- Download page: https://www.microsoft.com/download/details.aspx?id=26401
- Download: https://download.microsoft.com/download/6/e/d/6ed5f16d-2584-43b0-98c5-b9ecb66dcf23/VS80sp1-KB2538218-v2-X86-INTL.exe
- SHA-256: `353c714bd36976afac1bfe6327c525bb2a9ce4ac9d5f3421b24ea841ad2d1ead`
- Unpacked the same way to `C:\toolchains\msvc8-kb2538218\VC\LIB`.

It matches exactly the same 511 functions. Its libraries differ from 4053's, but not in any code the game uses, so
the game can't tell the two apart. We use 4053, the earliest that fits. The game was linked 2011-11-02, after both
updates, so the link date doesn't settle it either.

`oldnames.lib` and `RunTmChk.lib` added nothing: 9 matches, all already found in `libcmt`.

Still unexplained: about 150 functions in the runtime's address range match none of these libraries. The suspects
are other static libraries linked there: DirectX's `dxerr9`, `dxguid` and the d3dx helpers, and vendor SDK glue.

## 3. NVIDIA PhysX SDK 2.8.1

| | |
|---|---|
| Version | 2.8.1. The game calls `NxCreatePhysicsSDK(0x02080100)`, and `0x02080100` is `NX_PHYSICS_SDK_VERSION` for 2.8.1 |
| Download | https://developer.download.nvidia.com/PhysX/2.8.1/PhysX_2.8.1_SDK_Core.msi |
| File | 58,781,696 bytes, signed by NVIDIA Corporation (Authenticode: Valid) |
| SHA-256 | `d9fd474efc602c1428420759d31be4ced6c027bbbe5b76fc83fda6372d17b501` |
| Goes to | `C:\toolchains\physx281` |

NVIDIA no longer links to the 2.x SDKs from any page, but the file is still on its download server. Copies of the
same URL in the Internet Archive go back to 2008, if it ever disappears.

Unpacking: check the signature first (PowerShell: `Get-AuthenticodeSignature PhysX_2.8.1_SDK_Core.msi`), then
`msiexec /a PhysX_2.8.1_SDK_Core.msi /qn TARGETDIR=C:\toolchains\physx281`. The SDK is then in
`C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1\`. In it:
- `Tools\NxuStream2\` is the source of NxuStream, compiled into the game. That is the `NXU::` classes, with its own
  copy of TinyXML (`NXU_tinyxml.cpp`).
- `SDKs\` holds the headers and import libraries for Physics, Foundation, Cooking, NxCharacter and PhysXLoader. The
  game reaches these DLLs through virtual calls (NxScene, NxActor, NxShape...); the headers name those vtable slots.

Status: NxuStream2 built with the game's flags (`tools/third_party/build_nxustream.py`): all 21 sources
compile with `WIN32` and `NDEBUG` defined (COLLADA and both stream formats are unconditional), into
`third_party/built/nxustream2-2.8.1-O2Ob1.lib` and `-O2.lib` (about 4,100 functions each). Recipe in
`BUILD.md` (§3–§4). Matching them against the exe is addr-lib-agent's libmatch.

## 3a. DirectX SDK (November 2007)

| | |
|---|---|
| Version | November 2007: the game imports `d3dx9_36.dll`, the D3DX of that release |
| Download | https://archive.org/download/dxsdk_november2007/dxsdk_november2007.exe (Microsoft no longer hosts it) |
| File | 448,582,184 bytes, signed by Microsoft Corporation (Authenticode: Valid) |
| SHA-1 / SHA-256 | `bf900a1a2e54f189cf310b6429d1fbdb00636c16` (the archive's) / `dc789eed5db80f8fec2ebbc02f3d3cd9ff6acc42cff6f30d33dda6005e25ffe1` |
| Goes to | `C:\toolchains\dxsdk-nov2007` |

Unpacking, without running it: `7z x DXSDK_Nov07.exe` gives `dxsdk_nov2007.exe`; `7z x` that into
`C:\toolchains\dxsdk-nov2007\x`. `x\Include` has `d3dx9*.h`, `dinput.h`, `dsound.h`; `x\Lib\x86` has `d3dx9.lib`,
`dinput8.lib`, `dxguid.lib`, `dsound.lib`. Used by the measuring link today. Not yet on the checker's include path:
its `d3d9.h` is newer than the Vista SDK's, so adding it changes every file that includes `d3d9.h` and needs those
files checked first.

## 3b. FMOD Ex 4.24 (programmer's and designer API headers)

| | |
|---|---|
| Version | The game ships `fmodex.dll` and `fmod_event.dll` 4.24.24; the headers used are 4.24.16's, the same 4.24 branch (`fmodapi42416win32-installer.exe`). FMOD Ex is no longer downloadable from FMOD |
| File | 12,714,231 bytes, not signed (FMOD did not sign its installers then) |
| SHA-1 / SHA-256 | `cf44471333b3f8c1de236f105775efd1b251b009` / `9424a2be2eeadd200eee2e91af43e7e54ff0cdb5edf58a83532bae804f4e1b25` |
| Goes to | `C:\toolchains\fmod-4.24.16` (`7z x` the installer, never run it) |
| Proof it fits | A unit taking the address of every FMOD function the game imports, compiled against `api\inc\fmod.hpp` and `fmoddesignerapi\api\inc\fmod_event.hpp` with `WIN32` defined, references exactly the exe's 67 FMOD import names, none different (2026-11-23) |

`tools/daocheck.py` adds both include folders (`DAO_FMOD_ROOT` overrides the place). Write `#define WIN32` before
`#include <fmod.hpp>` or `<fmod_event.hpp>`: their `F_API` is `__stdcall` only under `WIN32`. Enum values and struct
layouts are 4.24.16's; where the game's code depends on one, its bytes confirm it.

## 4. Open-source libraries compiled into the game

These versions and builds were confirmed by byte matching. Full build recipes, defines, SHA-256 hashes, and scripts
are in `BUILD.md` (§3–§4); sources and builds go in the ignored `third_party\` folder. **Do not decompile
open-source or SDK libraries that match these upstream builds** — build and link against the upstream source/SDK
instead, and reserve decompilation for engine code, BioWare-modified library functions, and closed-source middleware
(`Scaleform`, `Fesl`, `DirtySDK`, `FaceFX`, `AMDMultiGPU`).

| Library | Version and build that matches | Compiler flags (VC8 SP1) | Source |
|---|---|---|---|
| zlib | 1.2.3, without the gz* layer | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | https://zlib.net/fossils/zlib-1.2.3.tar.gz |
| libjpeg | 6b, with `jmemnobs.c` (C++ front-end, `extern "C"`) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | https://www.ijg.org/files/jpegsrc.v6b.tar.gz |
| expat | 1.95.7: wide characters, DTD and namespaces on (C++ front-end, `extern "C"`) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | https://github.com/libexpat/libexpat/releases/download/R_1_95_7/expat-1.95.7.tar.gz |
| TinyXML (the game's own copy) | 2.5.3, without STL (`/DNDEBUG`) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | https://downloads.sourceforge.net/project/tinyxml/tinyxml/2.5.3/tinyxml_2_5_3.zip |
| TinyXML (inside NxuStream) | 2.4.3, without STL (bundled in PhysX 2.8.1 `NxuStream2`, `/DNDEBUG`) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | Bundled in PhysX 2.8.1 SDK |
| Logitech EZ LCD | Monochrome G-series SDK (`ezlcd-g15ping`, `UNICODE`) | `/O2 /Oy /GS /EHa /Gy /GF /MT /GR` | See `BUILD.md` §4 |

### Per-library compiler switches for closed-source middleware & CRT (binary-fingerprinted)

| Subsystem | Confirmed / Observed Flags | Evidence |
|---|---|---|
| Engine (`Game`, `Rendering`, etc.) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | Standard project flags (`EH%` 26–59%, `GS%` 26–59%) |
| `ThirdParty:CRT` (`libcmt` / `libcpmt`) | `/O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | 37.3% `push ebp; mov ebp, esp`, 171 `push imm8; pop reg` |
| `ThirdParty:Scaleform` | `/O2 /Ob1 /Oy /GS /Gy /GF /MT /GR` (**no `/EHsc`**) | `EH% = 0.1%` across 4,046 functions |
| `ThirdParty:Fesl` | `/O2 /Ob1` (or `/Ob2`) `/Oy /GS- /Gy /GF /MT /GR-` (**no `/EHsc`**) | `GS% = 0.2%`, `EH% = 0.2%` across 980 functions |
| `ThirdParty:DirtySDK` | `/O2 /Ob1 /Oy /GS- /Gy /GF /MT` (**`/GS-`**, pure C, **no `/EHsc`**) | `GS% = 0.0%` (`0/251`), `EH% = 0.0%`; `/GS-` was decisive for matching `SocketBind` and `SocketControl` (`0` vs `350`/`1907` under `/GS`). Remaining `lea reg,[zero+imm]` vs `mov reg,imm` diffs suggest VC8 RTM (`14.00.50727.42`) for prebuilt DirtySDK objects. |

## 5. The whole-program build (measuring link)

The exe's custom register conventions are all local to one object file, as VC8 makes them per file. Two tools build and link the whole tree, for measurement:

- `python tools/link/build_objs.py [--jobs 12]` compiles every `src` unit with its own flags
  (the game's, or the unit's `// FLAGS:` line) into `build/link/plain/objs/` (per file, through `daocheck.py --keep`,
  with the checker's results in `build/link/plain/manifest.json`). Incremental: a
  unit is rebuilt when its flags, its source or any project header it includes changes.
- `python tools/link/measure_link.py plain` links them with VC8's linker, the game's CRT (section 2), the
  third-party builds (section 4), the DirectX and PhysX SDK libraries and import libraries made from the exe's import
  table, then compares every annotated function in the linked image with the exe.
  - Symbols are renamed to the addresses the exe proves (`__dao_<address>`), unknown addresses supplied by an
    absolute-symbol gap object; `/OPT:NOREF,NOICF`.
  - The link runs `/FORCE:MULTIPLE /FORCE:UNRESOLVED`: a missing callee stays opaque, as a DLL import is. The image is a
    measurement, not a program.

**Resource compiler.** `rc.exe` 6.0.5724 (Windows Vista SDK ISO, package `WinSDKWin32Tools-x86`, unpacked without
running the installer) lives in `C:\toolchains\msvc8\SDK\Bin` (with `rcdll.dll`); `tools/rsrc_extract.py` builds the
game's resources with it and VC8's `cvtres`.

**Final link** (`python tools/link/final_link.py [--force]`, next to the measuring link, same plain objects and
bindings, output `build/final/DragonAge.exe`): the game's own flags (`/OPT:REF /OPT:ICF /LARGEADDRESSAWARE /FIXED:NO
/SAFESEH:NO /INCREMENTAL:NO /DEBUG /PDB:DragonAge.pdb`, the exe's subsystem, stack and heap), the import libraries in
the exe's import-descriptor order, no `/FORCE` (what fails is reported; `--force` writes an image anyway). Our own
vftables stay ours, references to the exe's import thunks are left to the import libraries, and the export table is
the exe's. After the link the resources are written with UpdateResource and the load configuration's
ProcessAffinityMask is set to 3. Every run writes `build/final/gaps.json` (+ `gaps_code.tsv`, `gaps_data.tsv`): the
references still bound to an exe address (absolute symbols in the gap object), code or data by the exe's section,
with the exe name and the objects referring to them. `--strict`: no `/FORCE` and no such reference; a success runs
the post-link steps and writes `build/final/DAOrigins.exe`, ready to run. Recipe and results: `docs/linking.md` section 3; the image it produces: `docs/image.md`.

## Doing it again

`python tools/third_party/fetch_toolchain_extras.py` repeats sections 2 and 3: download, hash check, signature check,
unpack. On 2026-11-19 it reproduced the libraries byte for byte. Section 1 is done by hand, as described above.
