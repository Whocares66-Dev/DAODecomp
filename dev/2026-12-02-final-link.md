# The final link (2026-12-02)

Claude Sonnet 5.5, branch claude/other-exe. Tool: `python tools/link/final_link.py [--force]` (docs/toolchain.md section 5).
Same plain objects and the same renaming/binding as the measuring link (`measure_link.prepare`), game's flags, no
`/FORCE` unless asked. Outputs in `build/final/`: `summary.json` (no force), `summary-force.json`, `DragonAge.exe` (with
`--force`), `.map`, `.pdb`, `link.log`. Compare: `python tools/link/pe_compare.py --link-dir build/final --image DragonAge`.
Measuring link unchanged: 24,592 identical / 4 equivalent / 1 differs (re-run after all changes).

## What the final link does (the recipe)

- Flags: `/OPT:REF /OPT:ICF /LARGEADDRESSAWARE /FIXED:NO /SAFESEH:NO /INCREMENTAL:NO /DEBUG /PDB:DragonAge.pdb
  /OUT:DragonAge.exe`, subsystem WINDOWS 4.00, stack 1 MB/4 KB, heap 1 MB/4 KB, `/ENTRY:WinMainCRTStartup` (all read from the
  exe's headers), `/INCLUDE:__load_config_used` (with /SAFESEH:NO the linker no longer pulls libcmt's loadcfg.obj; the exe has
  one). Without `--force` the link fails and writes no image; `--force` adds `/FORCE:MULTIPLE /FORCE:UNRESOLVED`.
- Libraries in the exe's import-descriptor order (winmm netapi32 version kernel32 user32 gdi32 advapi32 shell32 psapi
  fmod_event fmodex dinput8 d3dx9 d3d9 ws2_32 NxCharacter NxCooking PhysXLoader SpeedTreeRT binkw32 umbra ole32 oleaut32),
  then libcmt, libcpmt, the third-party libraries, the other system libraries. netapi32/psapi are stock libraries now.
  The Windows Server 2003 SP1 Platform SDK `Lib` (C:\toolchains\psdk-2003sp1\Lib) is first in the final link's library
  path (`linklib.PRIORITY_LIB_DIRS`): its import libraries carry the exe's hints.
- Binding: a reference whose bound address is an exe import thunk (Linker:ImportThunk, 301 bindings) is left to the import
  library (also in the measuring link; its numbers did not move). stdcall C imports whose exe name starts with `_`
  (binkw32 15, FMOD 2): `linklib.import_libs` writes short import objects with name type NAME, put into the DLL's library
  next to the descriptor members lib /def wrote (lib.exe crashes when given short import objects, so
  `linklib.write_archive` writes the archive).
- Our own vftables stay ours in the final link (`exe_vftables=False`): replacing them with the exe's tables, as the
  measuring link does, makes every virtual method unreachable for /OPT:REF (image .text 0.83 MB instead of 6.5 MB).
- Exports = the exe's table (153): our `/EXPORT` directives for names the exe does not export are dropped; the exe's names
  no object exports are added as `/ALTERNATENAME:<name>=__dao_<addr>` + `/EXPORT:<name>`.
- After the link: resources by UpdateResource (`rsrc_extract.write_resources`, rc.exe 6.0.5724 .res), then
  ProcessAffinityMask 3 in the load configuration.

## Export decision (item 13), source changes needed (src/ not edited)

The exe's 6 names we lack are all ICF-folded or never exported by our sources:
- `??1GFxLoader@@UAE@XZ` (0x0090C400): the destructor is defined (annotated) but `GFxLoader` is not exported in our header:
  mark it `GEXPORT` (`__declspec(dllexport)`), as the other GFx classes are. The final link adds the export by name today.
- `GAcquireInterface::CanAcquire/TryAcquire/TryAcquireCancel/TryAcquireCommit` and `GWaitable::IsSignaled`: five exports
  that the exe serves with one function at 0x004137C0 (`return true`, ICF-folded). include/gfx/GThreads.h declares them
  `GEXPORT virtual` but no object defines them separately (they are folded in our source). The sources need real
  definitions in a GFx file (so they exist and /OPT:ICF folds them again). Until then the link exports them as an alias of
  the exe's address: an absolute symbol, which link.exe rejects (LNK2016 "absolute symbol used as target of DIR32NB"), but
  with `--force` the table still has the 153 names.
- Extra export: `Graphics::GraphicsCapabilitiesDriver::GraphicsCapabilitiesDriver()` comes from `__declspec(dllexport)` on
  the constructor in include/Graphics/GraphicsCapabilitiesDriver.h line 10. The exe does not export it: remove the
  `dllexport` there. The final link drops its directive (`prepare(only_exports=...)`).

## Result (with --force; `build/final/DragonAge.exe`, pe_compare)

Matches the exe:
- File header and every optional-header field (LARGE_ADDRESS_AWARE, relocations present, subsystem 4.0 windows, linker 8.0,
  stack/heap), entry name `_WinMainCRTStartup`.
- Import descriptor order: identical for 22 of 23 DLLs (psapi missing, see below). All 10 stock DLLs' hints equal the exe's
  (0 differ). IAT DLL order same. ws2_32 and oleaut32 ordinals the same.
- Exports: 153 names, module name `DragonAge.exe`, no missing, no extra.
- Resources: 23 of 23, same tree and order, `.rsrc` 1,156,268 B, 0 bytes differ (data entry RVAs moved by the section
  distance).
- Load config: size 0x48, ProcessAffinityMask 3. Debug directory: one CodeView RSDS record, our pdb path
  `...\build\final\DragonAge.pdb` (the exe's `...\bin_Ship\DragonAge.pdb`, its GUID cannot be reproduced). TLS: one
  variable, 141 B template vs the exe's 142 (the extra byte is still unexplained).

Differs and why:
- **Sections** (virtual size, ours / exe): .text 6,536,602 / 7,177,898; .rdata 1,045,792 / 1,134,880; .data 232,088 /
  383,720; .tls 141 / 142; .rsrc 1,156,268 / 1,156,268; .reloc 462,272 / 532,642. Same order and names. No layout: functions are
  not at their exe addresses (object order is the next step). Shortfalls: code the exe has that no object defines
  (STL/engine template instances, dynamic initializers, zlib/jpeg declared by the sources: dev/2026-12-02-exe-sections.md
  fix list 6-8); .data (zero-initialized globals no source defines).
- **Link does not succeed without /FORCE**: 263 unresolved symbols (LNK2001/2019) plus the five absolute exports above.
  234 are virtual methods that our vftables reference by name and no object defines (e.g. `CGameObject::AsArea`; exe has
  them ICF-folded; sources need the definitions), 24 names the address library cannot place (library name), 3
  ambiguous, 2 other. The named ones: Umbra and SpeedTree functions declared by our sources with signatures that differ
  from the exe's import names (stand-in declarations: `Umbra::Object::set(int,bool)` vs the import
  `...Property...`, `CSpeedTreeRT::LoadTree(void*,int)` vs `LoadTree(const unsigned char*, unsigned int)`), `D3DXMatrixLookAtLH`
  declared as a C++ function instead of the d3dx9 header's stdcall C one, `std::wstring` destructor, `vector<unsigned>::
  push_back`, `Core::VectorIndexOf<unsigned>`. Fix by using the vendors' real headers and real templates in those sources.
  27,349 references still go to the exe's addresses as absolute symbols (LNK2016 warnings)
  until the layout/definitions replace them.
- **Imports** missing (of the exe's 442 or so): GetPrivateProfileStringW, WritePrivateProfileStringW, GetThreadLocale, PSAPI
  GetProcessMemoryInfo (psapi.dll missing), `D3DXMatrixLookAtLH`, `_FMOD_Memory_GetStats@8`, SpeedTreeRT 7 and umbra 21
  (the signature mismatches above), plus 31 imports nothing of ours references. Hints for the exe-derived libraries
  (fmod, bink, SpeedTree, umbra) differ: those import libraries are built from the exe's table and carry none.
  IAT 1,924 vs 2,064 B.
- **Load config**: SecurityCookie follows the layout; SEHandlerTable/Count: ours 0x400000 (image base: loadcfg.obj's
  absolute zero symbols relocated; with /SAFESEH:NO the linker defines none), the exe's 0 and 4 (count 4 still
  unexplained).
- **Reloc**: .reloc is 462,272 vs 532,642 B (fewer relocated references; follows the layout).
- Not measured: code_coverage.py does not apply (it needs the measuring image's compare.json at the exe's addresses).
  pe_compare gained `--image`.
