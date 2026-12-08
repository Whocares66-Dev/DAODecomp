# Building DAODecomp

This document is the single source of truth for setting up the toolchain, SDKs, and `/third_party` open-source libraries, compiling translation units, and running the whole-program verification link for **Dragon Age: Origins** (`DAOrigins.exe`, GOG `1.05.13263.0`).

Nothing in `C:\toolchains\` or `third_party/` is committed to git. All commands assume **PowerShell** (or Python) from the repository root (`C:\project\DAODecomp`) — **never Git Bash**, which rewrites `/O2`-style MSVC switches into POSIX paths.

---

## 1. Prerequisites & Environment Variables

| Requirement | Default Path | Override Env Var |
|---|---|---|
| Target game binary (`DAOrigins.exe`, GOG 1.05.13263.0) | Configured in `tools/daodb.py` | `DAO_EXE` |
| Sibling repo `DAOAddressLibrary` | `C:\project\DAOAddressLibrary` | `DAO_ADDRLIB` |
| Visual C++ 2005 SP1 (`cl` 14.00.50727.762) + Vista SDK | `C:\toolchains\msvc8` | `DAO_MSVC8_ROOT` |
| Visual C++ 2005 RTM (`cl` 14.00.50727.42), for RTM-built middleware (§2.1a) | `C:\toolchains\msvc8-rtm` | `DAO_MSVC8_RTM_ROOT` |
| VC++ 2005 SP1 ATL Security Update CRT (KB971090) | `C:\toolchains\msvc8-kb971090` | `DAO_CRT_ROOT` |
| NVIDIA PhysX SDK 2.8.1 | `C:\toolchains\physx281` | — |
| Windows Server 2003 SP1 Platform SDK import libraries (import hints), §2.3a | `C:\toolchains\psdk-2003sp1\Lib` | — |
| DirectX SDK (November 2007) | `C:\toolchains\dxsdk-nov2007` | `DAO_DXSDK_ROOT` |
| FMOD Ex 4.24.16 headers | `C:\toolchains\fmod-4.24.16` | `DAO_FMOD_ROOT` |
| Python 3.11+ (`pefile`, `capstone`) | System `PATH` | — |
| LLVM `clang-format` (for formatting modified C++) | `C:\Program Files\LLVM\bin\clang-format.exe` | — |
| 7-Zip (`7z`) | System `PATH` (for unpacking SDK archives) | — |

---

## 2. Compiler, CRT, and SDK Setup (`C:\toolchains\`)

None of these packages need to be installed; unpack them into `C:\toolchains\` using `msiexec /a` or `7z x`.

### 2.1 Visual C++ 2005 SP1 Compiler + Windows Vista SDK

- **Compiler:** `cl.exe` `14.00.50727.762`, `link.exe` / `lib.exe` `8.00.50727.762`
- **Source:** Windows SDK for Windows Vista Update (Feb 2007, `6.1.6000.16384.10`)
  - URL: `https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso`
  - Size: `1,237,436,416` bytes
  - SHA-256: `f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea`
- **Install runtime dependency:** `winget install Microsoft.VCRedist.2005.x86`
- **Unpack:**
  1. Extract `Setup\WinSDKCompiler-x86.msi` and `Setup\WinSDKBuild-x86.msi` from the ISO.
  2. Run administrative extracts:
     ```powershell
     msiexec /a Setup\WinSDKCompiler-x86.msi /qn TARGETDIR=C:\toolchains\dl\x\WinSDKCompiler-x86.msi
     msiexec /a Setup\WinSDKBuild-x86.msi    /qn TARGETDIR=C:\toolchains\dl\x\WinSDKBuild-x86.msi
     ```
  3. Copy `WinSDKCompiler-x86.msi\VC` → `C:\toolchains\msvc8\VC`.
  4. Copy `Include` and `Lib` from `WinSDKBuild-x86.msi` → `C:\toolchains\msvc8\SDK\`.
  5. *(Optional, for rebuilding resources via `tools/rsrc_extract.py`)* Extract `rc.exe` 6.0.5724 and `rcdll.dll` from `WinSDKWin32Tools-x86` in the same ISO → `C:\toolchains\msvc8\SDK\Bin\`.
  6. Verify: `C:\toolchains\msvc8\VC\Bin\cl.exe` reports `Version 14.00.50727.762 for 80x86`.

### 2.1a Visual C++ 2005 RTM Compiler (for RTM-built middleware)

Some prebuilt middleware libraries were compiled with VC8 **RTM** (`14.00.50727.42`), not SP1: **DirtySDK**
(`dirty.lib`) and **AMDMultiGPU** (`AtiMultiGPU.lib`); see the table in §3. Rich headers cannot tell RTM from SP1, since
both are build `50727`, but the code can. SP1's `c2.dll` rewrites `mov reg, imm` into `lea reg, [known_reg + disp]`
when a register's constant value is known, and these libraries never have that form. Source tuned under SP1 to dodge the
peephole (swapped branches, extra temporaries, `(char)` casts, `prev + 1` forms) is wrong under RTM; the plain source
matches.

A unit built this way carries a `// TOOLCHAIN: rtm` line, like `// FLAGS:`. `tools/daocheck.py` (and so
`job_daocheck.py` and the link build) then compiles it with `C:\toolchains\msvc8-rtm`. Headers, libraries and the
PDB/linker DLLs are SP1's; only the compiler binaries differ.

- **Source:** Microsoft's offline Visual C++ 2005 Express ISO (no longer on the Download Center), archived at
  `https://archive.org/download/vs-express-2005/VC.iso`
  - Size: `485,089,280` bytes
  - SHA-1: `1ae44e4eaf8c61c3a39e573fd6efd9889e940529`
- **Unpack (no install):**
  1. `7z e VC.iso Ixpvc.exe`, then `7z x Ixpvc.exe` → `vcsetup.msi` + `vcsetup1.cab`.
  2. Copy `C:\toolchains\msvc8` → `C:\toolchains\msvc8-rtm`.
  3. From `vcsetup1.cab`, extract these files over `C:\toolchains\msvc8-rtm\VC\Bin\`:

     | Cab file | Install as |
     |---|---|
     | `FL_cl_exe_____X86.*` | `cl.exe` |
     | `FL_c1_dll_____X86.*` | `c1.dll` |
     | `FL_c1xx_dll_67102_____X86.*` | `c1xx.dll` |
     | `FL_c2_dll_____X86.*` | `c2.dll` |
     | `FL_clui_dll_95594_ENU_X86.*` | `1033\clui.dll` |
  4. Verify: all four binaries report file version `14.00.50727.42 (RTM.050727-4200)`.

### 2.2 Static CRT Libraries — VC++ 2005 SP1 ATL Security Update (KB971090)

The game links the KB971090 CRT (`8.0.50727.4053`, matching 511 functions vs 484 for stock SP1).

- **Source:** `https://download.microsoft.com/download/d/2/3/d23f9f62-3dee-4ec0-b3b9-d64e9f573d1f/VS80sp1-KB971090-X86-INTL.exe`
- **SHA-256:** `38494dccecaa3fec1fd7b1cd9b93df5f77bee7305971513364e8fcf9339d3618`
- **Target:** `C:\toolchains\msvc8-kb971090\VC\LIB\` (`libcmt.lib`, `libcpmt.lib`, `oldnames.lib`, `RunTmChk.lib`)
- **Automated setup:** `python tools/third_party/fetch_toolchain_extras.py --only kb971090`
  *(Or manually: `7z x` the `.exe` → `.msp` → `PCW_CAB_VS_10837`, then rename the x86 `FL_<name>_lib_____X86.*` files.)*

### 2.3 NVIDIA PhysX SDK 2.8.1

The game calls `NxCreatePhysicsSDK(0x02080100)` (`NX_PHYSICS_SDK_VERSION` for 2.8.1).

- **Source:** `https://developer.download.nvidia.com/PhysX/2.8.1/PhysX_2.8.1_SDK_Core.msi`
- **SHA-256:** `d9fd474efc602c1428420759d31be4ced6c027bbbe5b76fc83fda6372d17b501`
- **Target:** `C:\toolchains\physx281` (`msiexec /a PhysX_2.8.1_SDK_Core.msi /qn TARGETDIR=C:\toolchains\physx281`, or `python tools/third_party/fetch_toolchain_extras.py --only physx281`)
- Provides `<NxPhysics.h>` headers, import libs (`PhysXLoader.lib`, `NxCooking.lib`, `NxCharacter.lib`), and `Tools\NxuStream2\` source.
- The exe was built against a slightly different 2.8.1 header revision than this installer's: some descriptors' layouts
  (`NxCompartmentDesc`, `NxTireFunctionDesc`) and `NxUserAllocator`'s overload order (the exe's vftable has the
  5-argument `mallocDEBUG` before the 3-argument one) differ. The SDK headers are never edited; the differences that
  reach a gate are listed in `dev/name-splits-exceptions.tsv`.

### 2.3a Windows Server 2003 SP1 Platform SDK import libraries (import hints)

The exe's import tables carry the hints of the Windows Server 2003 SP1 Platform SDK (5.2.3790.1830) import libraries, not the Vista SDK's (kernel32 `QueryPerformanceCounter` 675 vs 852; `CloseHandle` 52 vs 67). Measured: all 152 kernel32, 51 user32, 21 gdi32, 10 advapi32, and the shell32, winmm, version, netapi32, psapi, ole32 name imports match this SDK's libraries; ws2_32 and oleaut32 are imported by ordinal (no hint).

- **Source:** `https://download.microsoft.com/download/7/5/e/75ec7f04-4c8c-4f38-b582-966e76602643/5.2.3790.1830.15.PlatformSDK_Svr2003SP1_rtm.img` (414 MB data image)
- **SHA-256:** `7ef138b07a8ed2e008371d8602900eb68e86ac2a832d16b53f462a9e64f24d53`
- **Target:** `C:\toolchains\psdk-2003sp1\Lib` (only the 119 `.lib` files of `Setup\PSDK-SDK_Core_BLD-common.1.cab`; headers are not used). Automated: `python tools/third_party/fetch_toolchain_extras.py --only psdk2003sp1` (needs `7z`; nothing is installed).
- **Use in the link:** put this directory first in `LIB` (before `C:\toolchains\msvc8\SDK\Lib`) so kernel32/user32/gdi32/advapi32/shell32/winmm/version/netapi32/psapi/ole32 resolve to its import libraries; compile headers stay the Vista SDK's.

### 2.4 DirectX SDK (November 2007)

The game imports `d3dx9_36.dll`.

- **Source:** `https://archive.org/download/dxsdk_november2007/dxsdk_november2007.exe`
- **SHA-256:** `dc789eed5db80f8fec2ebbc02f3d3cd9ff6acc42cff6f30d33dda6005e25ffe1`
- **Target:** `C:\toolchains\dxsdk-nov2007\x\` (`7z x` into `x\`; provides `x\Include\` and `x\Lib\x86\{d3dx9,dinput8,dxguid,dsound}.lib`).

### 2.5 FMOD Ex 4.24.16 Headers

The game ships `fmodex.dll` / `fmod_event.dll` 4.24.24; the 4.24.16 headers match all 67 imported FMOD symbols.

- **Installer:** `fmodapi42416win32-installer.exe`
- **SHA-256:** `9424a2be2eeadd200eee2e91af43e7e54ff0cdb5edf58a83532bae804f4e1b25`
- **Target:** `C:\toolchains\fmod-4.24.16\` (`7z x` the installer; never execute it). Always `#define WIN32` before `#include <fmod.hpp>` or `<fmod_event.hpp>`.

---

## 3. Compiler & Linker Flags

Every unit is compiled one file at a time (the EA executable's Rich header lists `linker 8.0`, `904` `Utc1400_CPP`, `295` `Utc1400_C`, `66` VS2005, and `20` MASM 8.0 objects at build `50727`, plus DX9 SDK 7.1 objects at `4035` and `3` pre-RTM objects at `50327` — only plain C/C++ objects, zero `/GL` whole-program objects). Custom register conventions and callee register-preservation effects are per file: VC8 makes them when the callee's body comes earlier in the same file.

| Scope | Compiler | Flags | Notes |
|---|---|---|---|
| **Default Engine** (`Game`, `Rendering`, `GUI`, `Core`, etc.) | SP1 | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | `/Ob1` is critical — `/O2` alone over-inlines static helpers |
| **CRT** (`ThirdParty:CRT`) | SP1 | `/O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | Set via `// FLAGS:` in CRT units |
| **Scaleform GFx 2.2.61** (`ThirdParty:Scaleform`) | SP1 | `/O2 /Ob1 /Oy /GS /Gy /GF /MT /GR` | No `/EHsc`; version and header status in §3.1 |
| **FESL** (`ThirdParty:Fesl`) | SP1 | `/O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-` | No `/EHsc`, `/GS-`, `/GR-`; SP1, not RTM: the exe has SP1-only peepholes at 0x0041DD20, 0x0043E780, 0x0043E900 |
| **DirtySDK** (`ThirdParty:DirtySDK`) | **RTM** (§2.1a) | `/O2 /Ob1 /Oy /GS- /Gy /GF /MT` | Pure C, `/GS-`, no `/EHsc`; `// TOOLCHAIN: rtm` |
| **AMDMultiGPU** (`ThirdParty:AMDMultiGPU`, `AtiMultiGPU.lib`) | **RTM** (§2.1a) | engine default | All 5 functions match under RTM; `// TOOLCHAIN: rtm` |
| **expat 1.95.7** (`third_party/built/expat-...lib`) | SP1 (C++ front-end) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DXML_UNICODE_WCHAR_T /DXML_UNICODE /DCOMPILED_FROM_DSP /DXML_STATIC` | Compiled via `extern "C" { #include "*.c" }` `.cpp` wrappers (`tools/third_party/build.py --only expat`); C++ 1-byte `bool` codegen matches 259/259 functions (0 diffs) |
| **libjpeg 6b** (`third_party/built/libjpeg-...lib`) | SP1 (C++ front-end) | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` | Compiled via `extern "C" { #include "*.c" }` `.cpp` wrappers (`tools/third_party/build.py --only libjpeg`); matches 304/304 functions (0 diffs) |
| **TinyXML 2.5.3 / PhysX NxuStream2 / zlib 1.2.3** | SP1 | `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` (`+ /DNDEBUG` for TinyXML & NxuStream2) | Built by `tools/third_party/build.py` and `build_nxustream.py` (§4) |
| **Logitech EZ LCD** (`third_party/built/ezlcd-g15ping-O2.lib`) | SP1 | `/O2 /Oy /GS /EHa /Gy /GF /MT /GR /DWIN32 /D_WINDOWS /DNDEBUG /DUNICODE /D_UNICODE` | Built by `tools/third_party/build_ezlcd.py g15ping` (§4); `/O2 /EHa` matches 148 functions (+23 / +2,925 B vs `/O2 /Ob1 /EHsc`, 0 lost) |
| **NVAPI** (`src/ThirdParty_NVAPI/NVAPI_unit_01.cpp`) | SP1 | `/O2 /Ob1 /Oy /GS /EHsc /GF /MT /GR` | No `/Gy` — matches NVIDIA's single-section `nvapi.lib` so `/OPT:REF` keeps all 213 6-byte indirect jump stubs intact |

Per-file overrides live on comment lines inside a `.cpp` file: `// FLAGS: ...` for switches, `// TOOLCHAIN: rtm` for
the RTM compiler. Their SP1 matches still match under RTM; a function that only matches under RTM needs the line
(`lea reg, [reg+imm]` in our build where the exe has `mov reg, imm` is the sign).

### 3.1 Middleware versions

| Library | Version in `DAOrigins.exe` | Evidence | Notes |
|---|---|---|---|
| Scaleform GFx | **2.2.61** | the string `2.2.61` next to `gfxVersion` in `.rdata` | Some `include/gfx/` class layouts did not yet match this version (e.g. `GMutex` is ~7 ints with no pImpl; the `GASObject`/`GASTextFieldObject` constructors and the thread/memory classes), so the gfx headers are being reconciled to the exe's 2.2.61 layouts. The exe is the authority for member offsets and vtables. |
| NVIDIA PhysX | 2.8.1 | `NxCreatePhysicsSDK(0x02080100)` | §2.3 |
| FMOD Ex | 4.24.x (headers 4.24.16) | shipped `fmodex.dll` 4.24.24 | §2.5 |
| DirectX | d3dx9_36 (November 2007 SDK) | import table | §2.4 |

### 3.2 Function-Level Linking (`/Gy`) & Two-Bucket Debug Info (`/Z7` vs. No Debug Info)

Two VC8 SP1 toolchain behaviors govern `.text` folding parity with `DAOrigins.exe` under `link.exe /DEBUG /OPT:REF /OPT:ICF`:

1. **Keep `/Gy` on engine and middleware TUs:** `DAOrigins.exe` was compiled with `/Gy` across engine projects — proven by cross-TU folding of `.text$x` `__ehhandler$` stubs on non-inline functions (impossible without `/Gy`) and 1,898 folded `Stub::` bodies. Only `src/ThirdParty_NVAPI/NVAPI_unit_01.cpp` omits `/Gy` to match NVIDIA's single-section `nvapi.lib` object (keeping all 213 6-byte `jmp [slot]` stubs).
2. **Two-bucket debug-info split (`/Z7` vs. no debug info):** Under `link.exe /DEBUG /OPT:REF /OPT:ICF`, VC8 treats objects compiled **with debug info** (`/Zi` or `/Z7`, which emit associative `.debug$S`/`.debug$T` sections and no `.debug$F`) differently from objects compiled **without debug info** (which emit associative `.debug$F` FPO sections under `/Oy`):
   - **Non-EH functions** (`Stub::ReturnZero`, `Stub::NoOp`, leaf getters) and **`.text$x` `__ehhandler$` stubs** still fold to **1 copy** across both buckets.
   - **EH-bearing COMDAT functions** (`std::vector::_Xlen`, `std::map::erase`, `std::list::_Incsize`, `IntegerToECString`/`AssignInt`, `~MessageFactoryEntry`/`~BindingTextEntry`, `~PrintToLogWindowMessage`/`~SetClientOptionMessage`, `CreateFxActor`/`FxActor::CreateObject`, etc.) **do not fold across buckets** (staying at **2 copies**, even at `/OPT:ICF=10`).
   - BioWare's Visual Studio solution partitioned its static libraries into these two exact buckets (traceable in `DAOrigins.exe` via the 173 callers of `std::vector::_Xlen` at `0x00769830` vs. `0x00871E20` and 51 identical EH function pairs):
     - **Bucket B (with debug info, matching `libcpmt.lib`):** `App`, `Online`, `Fesl`, `Messaging` (`MessageFactoryEntry`), `Rendering`, `GUI`, `Physics`, `Data/TokenManager`, `Animation`, `Audio`, `D3DDriver`, late `Core`/`Rendering`.
     - **Bucket A (without debug info, matching `FaceFX`):** `Resources`, `GameGUI` (`BindingTextEntry`, `GUILogin`), `Data/SmartData`, `Game`, `World`, `Scripting`, `Conversation`, `GameModes`, `Save`, `ThirdParty:FaceFX`, `Core/NameRegistry`.
   - Compiling everything without debug info collapses both buckets together and over-folds `~62–65 KB` of `.text` (187 EH-bearing annotated pairs including 142 `RegisterText`/`RegisterBindingText` pairs cascading from `~MessageFactoryEntry` vs. `~BindingTextEntry`, plus ~340 STL pairs).
   - We use **`/Z7`** (never `/Zi`) for Bucket B (configured in `dev/debug-info-buckets.tsv` and applied by `tools/link/build_objs.py` and `tools/daocheck.py`), which produces the exact same `/DEBUG /OPT:ICF` folding behavior as `/Zi` while embedding debug info inside each `.obj` — avoiding `.pdb` write-lock contention during parallel `--jobs 18` builds and keeping `build/objcache` single-file cacheable.

---

## 4. Setting Up `/third_party` (Open-Source Static Libraries)

Open-source libraries compiled into `DAOrigins.exe` are **never checked into git** (`/third_party/` is gitignored). Closed-source middleware decomp (`src/ThirdParty_Scaleform`, `src/ThirdParty_Fesl`, `src/ThirdParty_DirtySDK`, `src/ThirdParty_FaceFX`, `src/ThirdParty_SpeedTree`, `src/ThirdParty_NVAPI`, `src/ThirdParty_AMDMultiGPU`, and BioWare-modified/SDK-inline files) stays tracked under `src/ThirdParty_*`.

### Directory Layout

```text
third_party/
  dl/       # Downloaded upstream archives & ezlcd SDK checkout
  src/      # Extracted untouched upstream sources (referenced by build scripts & headers)
    eastl-dao-59dbb36532c8/
    expat-1.95.7/
    ezlcd-g15ping/
    libjpeg-6b/
    nxustream2-2.8.1/
    tinyxml-2.4.3/
    tinyxml-2.5.3/
    zlib-1.2.3/
  build/    # Intermediate .obj files per library
  built/    # The 6 final .lib archives linked by tools/link/measure_link.py
```

### The 6 Linked Open-Source Libraries

All 6 libraries are built with VC++ 2005 SP1 (flags in §3, plus the library-specific defines below) and placed in `third_party/built/`:

| Output `.lib` | Upstream Version | Source URL | Archive SHA-256 / Pin | Defines & Build Command |
|---|---|---|---|---|
| `zlib-1.2.3-O2Ob1.lib` | zlib `1.2.3` | `https://zlib.net/fossils/zlib-1.2.3.tar.gz` | `1795c7d067a43174113fdf03447532f373e1c6c57c08d61d9e4e9be5e244b05e` | None; 10 `.c` files (`adler32 compress crc32 deflate inffast inflate inftrees trees uncompr zutil`; excludes `gzio.c`, `infback.c`) |
| `libjpeg-6b-jmemnobs-O2Ob1.lib` | libjpeg `6b` | `https://www.ijg.org/files/jpegsrc.v6b.tar.gz` | `75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d` | Copy `jconfig.vc` → `jconfig.h`; 46 library `.c` files (`jc*`, `jd*`, `jfdct*`, `jidct*`, `jquant*`, `jutils`, `jerror`, `jmemmgr`, `jcomapi`, `jmemnobs`; excludes `cjpeg`/`djpeg`/`jpegtran`/`cdjpeg`) compiled as C++ via `extern "C" { #include "*.c" }` (`tools/third_party/build.py --only libjpeg`) — matches 304/304 including `_update_box` |
| `expat-1.95.7-wchar-dtd-ns-O2Ob1.lib` | expat `1.95.7` | `https://github.com/libexpat/libexpat/releases/download/R_1_95_7/expat-1.95.7.tar.gz` | `c94817c67c8ff0d244092c19f5713ea8c76a9a19075ff6031d4ef93ec7b66256` | `/DXML_UNICODE_WCHAR_T /DXML_UNICODE /DCOMPILED_FROM_DSP /DXML_STATIC` (`lib/winconfig.h` already defines `XML_NS` and `XML_DTD` under `COMPILED_FROM_DSP`); 3 `.c` files in `lib/` (`xmlparse.c`, `xmlrole.c`, `xmltok.c`; `xmltok_impl.c` and `xmltok_ns.c` are `#include`d by `xmltok.c`) compiled as C++ via `extern "C" { #include "*.c" }` (`tools/third_party/build.py --only expat`) — matches 259/259 including `_doContent` and `_doProlog` |
| `tinyxml-2.5.3-nostl-O2Ob1.lib` | TinyXML `2.5.3` | `https://downloads.sourceforge.net/project/tinyxml/tinyxml/2.5.3/tinyxml_2_5_3.zip` | `143590aa5930c1326315fb9fe3c0aab316a43751a44582dedd69331004b2c6a1` | `/DNDEBUG` (no `TIXML_USE_STL`); 4 `.cpp` files (`tinyxml.cpp tinystr.cpp tinyxmlerror.cpp tinyxmlparser.cpp`) |
| `nxustream2-2.8.1-O2Ob1.lib` | PhysX `2.8.1` NxuStream2 | Built directly from `C:\toolchains\physx281\...\Tools\NxuStream2` (21 `.cpp` files, nothing excluded) | Signed PhysX 2.8.1 MSI above | `/DWIN32 /DNDEBUG`, run `python tools/third_party/build_nxustream.py` (embeds TinyXML 2.4.3 inside `namespace NXU`) |
| `ezlcd-g15ping-O2.lib` | Logitech G-series monochrome EZ LCD SDK | `https://github.com/jakubsuchybio/Util-G15-ping/archive/e11eff0a057989bc3ee0ddfe314a39168582eb64.zip` | Commit `e11eff0a057989bc3ee0ddfe314a39168582eb64` | Place `include/SDK` → `third_party/dl/ezlcd-g15ping/include` and `src/SDK` → `third_party/dl/ezlcd-g15ping/src`, then run `python tools/third_party/build_ezlcd.py g15ping` (`/O2 /EHa /DWIN32 /D_WINDOWS /DNDEBUG /DUNICODE /D_UNICODE`; compiles 13 `.cpp` files, excluding `LCDOutput.cpp` which is decompiled in `src/ThirdParty_LogitechLCD/CLCDOutput.cpp`; matches 148 functions, +23 / +2,925 B vs `/O2 /Ob1 /EHsc`) |

> **Note:** `third_party/src/tinyxml-2.4.3/` (SHA-256 `d8ed3964a9417bf7a64c99f8233048fb8a58f0c910f927814759078743e59729`) is also extracted for header reference where `NXU` units include TinyXML 2.4.3 headers.

> **Versions the exe embeds (measured against the exe's functions with the game's flags):**
> - zlib 1.2.3 and libjpeg 6b: identical (the exe's `zcalloc` is the game's own). Sources declaring their functions must use C linkage (`extern "C"`), or the C++-mangled names bind to exe addresses and the library members are never pulled.
> - TinyXML is 2.5.3 (every 2.5.3 error string is in the exe; 2.4.x and 2.6.x are worse fits) built with `/DNDEBUG` (without it `assert(cfile)` code is emitted in the `Print` functions).
> - PhysX NxuStream2 is the stock PhysX 2.8.1 `Tools/NxuStream2` source (its bundled TinyXML 2.4.3 copy included) built with `/DNDEBUG`: the exe has none of its `assert()` code (`SchemaBlock::store`, `~SchemaBlock`, the `CustomCopy` getters, `SchemaXML::preParse`, the TinyXML copy); 857 of its functions are the exe's byte for byte against 780 without it, none lost.
> - expat is 1.95.7 (1.95.5/6/8, 2.0.x are worse), compiled with the C++ front-end (`extern "C" { #include "*.c" }` in `tools/third_party/build.py`): C++ 1-byte `bool` codegen matches `_doContent` (3,280 B) and `_doProlog` (6,000 B) with 0 bytes diff (259/259 identical). Likewise libjpeg 6b compiled with the C++ front-end matches `_update_box` (1,031 B) with 0 bytes diff (304/304 identical).
> - EZ LCD: the exe's wrapper (`lgLcdConnectContextExW`, `CEzLcdPage : CLCDManager`, virtual `CEzLcd`) is the Logitech G-series LCD SDK 3.x one (EX API); the g15ping fork is the older 1.x wrapper (no Ex API). No archive of the 3.x wrapper could be obtained (Logitech removed the LGS downloads), so the 4 differing functions stay.
> - CRT: `libcmt` of KB971090 (identical to KB2538218's code; the SP1/RTM `libcmt` differs in 62 objects, and the exe agrees with KB971090 in 68 of 84 functions there against 26). The remaining differing names are mostly pairing noise (`_invoke_watson` exists twice in `invarg.obj`, the exe address is paired to both) plus `output.obj`/`open.obj` internals.

### Header-Only Sources: EASTL and EABase

FESL's containers are EA's open-source template library, EASTL, with its base headers EABase (BSD 3-clause licence;
the notices are in the headers, and the 2016 revision's licence text is the tree's `LICENSE-electronicarts-EASTL`).
Nothing is built from it: its headers are on the compile include path. The source is one pinned commit of the
`dao-decomp` branch of the EASTL fork, fetched by `python tools/third_party/fetch_sources.py` (downloads the archive
into `third_party/dl/eastl/`, checks the sha256, unpacks it with `tools/third_party/extract.py`):

| `third_party/src/` folder | Source | Commit (`daodb.EASTL_COMMIT`) | Archive URL | Archive SHA-256 |
|---|---|---|---|---|
| `eastl-dao-59dbb36532c8` | `https://github.com/Whocares66-Dev/EASTL`, branch `dao-decomp` | `59dbb36532c825de81ceadacaa08325644631c24` | `https://github.com/Whocares66-Dev/EASTL/archive/59dbb36532c825de81ceadacaa08325644631c24.zip` | `cf6579019a761a56c7559287d99d1b8770b903822c007b0a8377262ddab1d995` |

The branch starts from the original upstream, `https://github.com/paulhodge/EASTL` commit
`b76917f2a8e6348a2dfd9068c4a2e5462ad31461` (EA's EASTL as published in 2010: vector, list, string, the fixed
containers, red-black tree, hashtable, `fixed_string.h`), and adds two commits:

1. **The revision the game was built with.** Two behaviours differ from the 2010 snapshot, and both are in EA's later
   public EASTL:
   - `allocate_memory`: an `EASTL_FORCE_INLINE` overload taking the container's alignment and offset as template
     arguments (`allocator.h`), called by `vector.h`, `list.h`, `internal/red_black_tree.h` and
     `internal/hashtable.h`. With the 2010 out-of-line four-argument template, VC++ 2005 emits `allocate_memory` as its
     own function, which also references the aligned `allocate` overload; the exe has no such function.
   - `fixed_map()`: the node pool is constructed on `mBuffer` directly, with no `mAllocator.reset(mBuffer)` afterwards,
     as `ServiceHubImpl::ServiceHubImpl` (0x0042FE80) does.
2. **Files taken unmodified from `https://github.com/electronicarts/EASTL` commit
   `ef2dac0531b3cb2cc2a1ff68e5507adfb2579fbf`** (EASTL 3.0, BSD 3-clause): `include/EASTL/vector_map.h` (FESL uses
   `eastl::vector_map`, which the 2010 snapshot lacks), `include/EASTL/initializer_list.h` (included by `vector_map.h`;
   on VC++ 2005, which has no `std::initializer_list`, it supplies one) and `include/EABase/` (from
   `test/packages/EABase/include/Common/EABase`, replacing the 2010 snapshot's older EABase), plus its `LICENSE` as
   `LICENSE-electronicarts-EASTL`.

Include order (`daodb.THIRD_PARTY_INCLUDE`, used by every compile and parse through `tools/pch_build.py`
`include_dirs()`): the repository's `include/`, the compiler, platform and middleware SDKs, TinyXML, then the fork's
`include/` (which has both `EASTL/` and `EABase/`), and the DirectX SDK last. The FESL units configure EASTL on the
compile line: `/DEASTL_USER_DEFINED_ALLOCATOR` in their `// FLAGS:` line (the allocator's members are FESL's own, out
of line).

> `third_party/src` and `third_party/built` are kept read-only (`attrib +R /S /D`) so a stray recursive delete fails; clear it with `attrib -R /S /D third_party\src third_party\built` before a rebuild.

Helper build scripts in `tools/third_party/`:
- `python tools/third_party/build.py` — builds `zlib`, `libjpeg`, `tinyxml`, and `expat` variants
- `python tools/third_party/build_nxustream.py` — builds `nxustream2-2.8.1-O2Ob1.lib`
- `python tools/third_party/build_ezlcd.py g15ping` — builds `ezlcd-g15ping-O2.lib` (and `O2Ob1`) with `/EHa`
- `python tools/third_party/fetch_sources.py` — fetches and unpacks the EASTL/EABase headers (the fork's pinned commit)

---

## 5. Building & Verifying the Project

### Single Translation Unit Check (Byte Accuracy)

Compile a `.cpp` file with VC++ 2005 SP1 and byte-compare every `// FUNCTION: 0x...` against `DAOrigins.exe`:

```powershell
# Standard repo file:
python tools/daocheck.py src/Game/PlotManager.cpp

# Full instruction diff on failure:
python tools/daocheck.py --full src/Game/PlotManager.cpp

# Scratch candidate with local header overlay in scratch/<ADDR>/include/ (--full MUST come AFTER path):
python tools/job_daocheck.py scratch/0x0058A550/candidate.cpp --full
```

### Whole-Program Plain Build & Measuring Link

Build all translation units incrementally into COFF objects under `build/link/plain/objs/`, then link against KB971090 CRT, all `third_party/built/*.lib` archives, Windows/DirectX/PhysX SDK `.lib`s, and exe-derived import libraries, and byte-compare every linked function against `DAOrigins.exe`:

```powershell
python tools/link/build_objs.py --set plain --jobs 18
python tools/link/measure_link.py plain --jobs 8
```

A clean build passes with:
- `0 failed` object builds
- `link exit 0`
- `differs: 0`
- `duplicate_symbols: 0` and zero regressions in `unresolved_symbols`

### DLC Passwords (`OnlineFeatures::UnlockErfSource`)

`OnlineFeatures::UnlockErfSource` (`0x00487840`, `src/Online/OnlineFeatures.cpp`) unlocks encrypted DLC `.erf` archives with obfuscated built-in passwords the exe keeps in `.rdata`. The repository never holds their bytes: the source declares each one by name only (`extern const char DAT_<address>[9]; // KEYDATA`), and `tools/link/build_objs.py` runs `tools/extract_keys.py` first, which reads those addresses from your own `DAOrigins.exe` and writes their definitions to the ignored `build/generated/keys.cpp` (built and linked like any unit). Never commit or distribute that file. `tools/lint.py` rejects any source that spells a password out.

### Quality & Consistency Gates

```powershell
# Run the full verification suite (build_objs, pure_link, measure_link, lint, name_splits, comdat_gate):
python tools/link/gate_all.py --jobs 12

# Format modified C++ files:
& "C:\Program Files\LLVM\bin\clang-format.exe" -i --style=file <files...>

# Enforce zero stand-ins, hacks, naked/inline asm, or hardcoded addresses:
python tools/lint.py --strict

# Verify header layouts, sizes, vftables, and // 0xADDR method ABIs:
python tools/header_gate.py . <base> HEAD
python tools/method_check.py --all include/<Header>.h

# Verify DAOAddressLibrary ID stability after any naming update:
python C:\project\DAOAddressLibrary\tools\addrlib.py kept
```

---

## 6. Pure-Linked `DAOrigins.exe` (Built on Your Machine)

`tools/link/pure_link.py` links all compiled objects directly with Visual C++ 2005's `link.exe` — **no `/FORCE`, no `/ALTERNATENAME`, no COFF rewrites, and no binary pieces stitched in from the original `.text`**. Only the DLC password bytes (`build/generated/keys.cpp`) and PE resources (`build/rsrc/DAOrigins.res`) are extracted locally from **your own** `DAOrigins.exe` (GOG `1.05.13263.0`) into the git-ignored `build/` folder, which must never be committed or shared.

```powershell
python tools/link/build_objs.py --set plain --jobs 12
python tools/link/pure_link.py
```

- **Outputs (`build/pure-exe/`):** `DAOrigins.exe`, `DAOrigins.map`, and `DAOrigins.pdb` (for full crash symbolization).
- **Whole-binary parity check:** `python tools/link/pure_diff.py` transitively compares reachable functions, COMDATs, and vftable slots in `build/pure-exe/DAOrigins.exe` directly against `DAOrigins.exe`.
- **Crash triage (dev only):** `python tools/exe_triage.py --exe <bin_ship>\DAOrigins.exe --map build/pure-exe/DAOrigins.map [--break SYMBOL[+off]] [--peek SYMBOL]` runs the exe under a lightweight debugger and symbolizes unhandled exceptions from the map.

**Running it.** The build never writes into a game folder. Copy `build/pure-exe/DAOrigins.exe` over the one in the game's `bin_ship` folder (keep a backup of the original) and start it as usual. The game finds its data from its working directory: the game root is the working directory if it has a `modules` folder, else its parent (so `bin_ship` works); the user folder is `Documents\BioWare\Dragon Age\` (saves under `Characters\`, settings under `Settings\`); the registry key `HKLM\SOFTWARE\BioWare\Dragon Age` supplies the installed language code. The Steam and EA builds of 1.05 are different executables (a DRM wrapper, another link), but their data is the same version.
