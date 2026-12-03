# The image besides data contents: .text coverage, imports, resources, TLS, headers

Tools (outputs in `build/`, ignored): `python tools/link/code_coverage.py [--link-dir build/link/plain]` for `.text`,
`python tools/link/pe_compare.py [--link-dir ...] [--image NAME]` for headers, imports, exports, TLS, load config, debug
directory and entry point, `python tools/rsrc_extract.py` for resources. Data sections are in `docs/data.md`.

## 1. .text

`code_coverage.py` pairs every non-annotated code symbol of the measuring link with an exe address, from these sources
in turn: the learned bindings of all objects (`manifest.json`), the address library by name (`linklib.alias_table`; an
ambiguous name's candidates are each compared and kept only where identical), propagation from identical pairs
(absolute operands and call targets paired position by position, EH handler stubs pairing unwind funclets and catch
blocks, template vftables pairing their slots), pieces that run on into the next one, and references. Each pair is
compared with `Comparer.compare_at` (the same masking as `measure_link`), our size being up to our next symbol with
`int3` trimmed.

Categories of the exe's `.text`: identical annotated functions, identical other functions, NONMATCHING (equivalent),
differing annotated and other functions, exe functions with no counterpart in our image, `int3`/`nop` padding. About 90%
of the bytes are identical; the rest is mostly code no source of ours produces.

Exe functions with no counterpart are mainly:

- STL template instances the original objects emitted. Callers in our sources use declarations that hide the template
  body, so nothing instantiates it and the call stays bound to the exe's address.
- Dynamic initializers (`.text$yc`) and atexit destructors (`.text$yd`) of globals our sources do not define with their
  constructors.
- The deflate side of zlib and libjpeg's transcoding functions. `src/Network/CNetLayer.cpp` declares `compress2` and
  `uncompress`, and `GFx_block_00908000_3.cpp` declares `jpeg_write_coefficients`, as C++ functions, so the libraries'
  members are never pulled; they should include the library headers (`extern "C"`).
- Small source functions (`Stub::` ICF folds, one-`jmp` forwarders) and a few functions not decompiled yet.

Our `.text` is larger than the exe's because `/OPT:NOREF` keeps every COMDAT and `/OPT:NOICF` keeps what the exe folded.

Differing non-annotated functions: about 150 are identical in another object's COMDAT copy (the link kept a different
copy; the original file order picks the exe's); the others are real code generation differences (register choice, a
different frame, an inlined destructor, a tail `jmp` where the exe has a body), which need header or inlining work.

Prebuilt libraries and CRT differ from the exe in few functions:

- expat `doContent` and `doProlog` differ in register allocation deep inside; libjpeg `_update_box` in one compare's
  operand order.
- The game's TinyXML has `TiXmlNode` members 8 bytes lower than the version in `third_party/`, and its EZ LCD wrapper has
  `CEzLcd` members 0x18 lower: other versions or builds.
- CRT: `_invoke_watson`, `_invalid_parameter`, `ArrayUnwindFilter`, `__snwprintf_l` and a few more differ at the start.
- NVAPI, DirtySDK members and ATL have no library linked for them.

## 2. Imports

The exe imports from 23 DLLs. The descriptor order is the order in which the original link line met each DLL (winmm,
netapi32, version first; ole32, oleaut32 last); the IAT lists DLLs by name; WS2_32 (27) and OLEAUT32 (4) are imported by
ordinal; the order inside a DLL is the order references were met (object order).

Why the imports differ without the final link's recipe:

- References bound to the exe's import thunks never pull the import (Umbra, SpeedTreeRT, Netbios, `GetProcessMemoryInfo`,
  `D3DXMatrixLookAtLH`, `FMOD_Memory_GetStats`); the final link leaves them to the import library.
- binkw32 and two FMOD functions are imported as `_Name@n`. `lib /def` writes name type NOPREFIX for them, so short import
  objects with name type NAME are written instead.
- Library members that `/OPT:NOREF` keeps and the exe dropped bring extra imports (GDI32 `CreatePen`, `TextOutW`,
  `MoveToEx`, `LineTo`, `SetPixel`; USER32 `FrameRect`, `DrawIconEx`; some KERNEL32 date and console functions).
- Import hints come from the SDK whose import libraries were used. The exe's hints match the Windows Server 2003 SP1
  Platform SDK (`QueryPerformanceCounter` hint 675), not the Vista SDK's (852). The exe-derived import libraries
  (fmod, SpeedTree, bink, umbra) carry no hints; the vendors' real `.lib` files would.

## 3. Resources

`tools/rsrc_extract.py` extracts all 23 resources (4 bitmaps, 15 icon images, 2 icon groups, version, manifest; English
US) to `build/rsrc/res/`, writes a UTF-16 `DAOrigins.rc` (bitmaps as `.bmp`, the version as a VERSIONINFO block decoded
from the bytes, the manifest raw) and `icons.res` (rc.exe cannot number icon images as the exe does), and compiles them
with `rc.exe` 6.0.5724 (Windows SDK tools, kept in `C:\toolchains\msvc8\SDK\Bin` with `rcdll.dll`) and `cvtres`
8.00.50727.762.

Linking the compiled `.res` gives identical data in the same tree order but different directory-table versions, code
page and alignment. Writing it with the Windows UpdateResource API into the linked image (delete existing resources,
then each one) reproduces `.rsrc` byte for byte (code page 1252, the build machine's ANSI code page). The original
resources were evidently written after the link the same way.

## 4. TLS, load configuration, debug directory, entry point, headers, exports

- Entry point: `_WinMainCRTStartup` from libcmt's `wincrt0.obj`, identical.
- TLS: one variable, `g_poolTls` (`src/Core/ECMemory.cpp`), at offset 8, 0x84 bytes, used by three `ECMemory` functions.
  The exe's TLS template is one byte larger than ours; no exe code reads that byte.
- Load configuration (0x48 bytes, `loadcfg.obj`): the exe has ProcessAffinityMask 3 (set after the link; link.exe does
  not write it), SEHandlerTable 0 and SEHandlerCount 4 (no SafeSEH table, so `/SAFESEH:NO`; the count of 4 is
  unexplained), SecurityCookie at `__security_cookie`.
- Debug directory: one CodeView RSDS record (0x78 bytes in `.rdata`) naming the original `DragonAge.pdb` with a GUID that
  cannot be reproduced.
- Headers: LARGE_ADDRESS_AWARE with relocations, linker 8.0, subsystem 4.0 Windows, stack and heap 1 MB / 4 KB, plus a
  security directory (an Authenticode signature) after the sections, which is outside the goal.
- Exports: module name `DragonAge.exe`, 153 names. Six are ICF-folded or not exported by our sources (see
  `docs/linking.md`).

## 5. Open items for the final image

- Sections: our `.text`, `.rdata` and `.data` are smaller than the exe's because of code and data no source defines yet
  (STL and engine template instances, dynamic initializers, zero-initialized globals); `.reloc` follows.
- Functions are not at their exe addresses until the layout work is complete (`docs/layout.md`).
- Third-party versions: TinyXML, the EZ LCD wrapper, expat codegen and CRT members differ from the exe's builds.
