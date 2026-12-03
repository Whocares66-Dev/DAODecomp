# Linking: the measuring link, the final link, and declaration-count ties

## 1. The measuring link

`tools/link/build_objs.py` and `tools/link/measure_link.py` check that every translation unit builds and links as one
program.

1. `build_objs.py --set plain` compiles every `.cpp` in `src/` with VC8 SP1 and its own flags (or its `// FLAGS:`
   override) into `build/link/plain/objs/`, and caches each object's `daocheck.py` symbol-to-address bindings.
2. `linklib.py` renames each object's proven references and definitions to one canonical symbol per address
   (`__dao_<address>`), so the objects agree with each other.
3. Link inputs: all `src/` objects, the KB971090 CRT (`libcmt.lib`, `libcpmt.lib`), the six built open-source libraries
   in `third_party/built/` (`nxustream2`, `expat`, `libjpeg`, `ezlcd`, `zlib`, `tinyxml`), the Windows, DirectX and
   PhysX libraries, import libraries made from the exe's import table, and a gap object that supplies addresses no
   source defines yet. Git worktrees share the main checkout's `third_party/built/`.
4. The link runs with `/OPT:NOREF,NOICF` and every annotated `// FUNCTION: 0x...` in the linked image is compared byte
   for byte with `DAOrigins.exe`. Missing callees stay opaque (`/FORCE:MULTIPLE /FORCE:UNRESOLVED`): the image is a
   measurement, not a program.

Before linking, `measure_link.py` checks every object against its unit's content hash (`build_objs.plan`: flags,
source, project headers, checker) and rebuilds the stale ones; a unit that stays stale (a failed compile) stops the
link. `--allow-stale` measures the objects as they are and says so in the summary line and `summary.json`.

Reported classes: identical, equivalent (registered NONMATCHING), differs, unresolved symbols, duplicate symbols, name
splits, unproven references, type mismatches.

### Name splits: one exe address, one name

Renaming every bound reference to `__dao_<address>` makes two different declarations of one thing link as one: a global
declared with different types in two files (`ECDynArray<int>::s_default` beside `ECDynArray<unsigned int>::s_default`
for one exe variable), a call to a wrongly named or mistyped function, a placeholder or stand-in struct beside the real
class. In a real link they are two symbols: a second copy of a variable, or a call that reaches the exe's code.
`tools/link/name_splits.py`, run by `measure_link.py` before the link, collects for every exe address the decorated
names our objects use for it (each object's learned bindings, the measuring link's bindings, the annotated definitions)
and reports, in `build/link/plain/name_splits.json` and as `name_splits N` in the summary line:

- **several names** for one address. Allowed only on evidence: code the linker folded (`/OPT:ICF`: each name is the
  address library's name there or one `folds.csv` lists for it, template arguments aside; or the library names it
  `Stub::`; or the exe's vftables use it in several slots; or the names are instances of one template, each defined by
  us; or our definitions of all the names are identical as the linker compares them: bytes and relocation targets)
  (the template-instance rule is safe only because the custom exe build keeps bodies that are not identical apart:
  `tools/link/exefill.py`'s same_body rule binds a reference to one instance only when its body is the exe's), pooled read-only constants (`??_C@` string literals, `__real@`,
  `__xmm@`, `$SG`, identical vbtables `??_8`) and a function's exception tables. Never two declarations of one function
  (the same qualified name with other parameter, return or access decoration), never a writable variable (`.data`,
  `.bss`, `.tls`);
- **undefined name**: a name bound to the address that no object or library defines while another name for it is
  defined (the reference reaches the exe's copy, not ours);
- **several addresses**: a writable variable's name bound to more than one exe address (one variable of ours standing
  for several per-unit statics or template statics of the exe).

The same tool checks the bindings themselves (one wrong address needs no split):

- **unproven_refs**: names our objects reference that no object or library defines (the custom exe resolves them to
  exe addresses), bound without proof: by the address library's name only, a parameter-shape guess, or a placeholder
  name. A name is proven when some object's matched function relocates to it (daocheck's learned bindings), or when
  it fills a slot of a vftable or other initialized data of ours that matched code binds to an exe address and the exe
  holds the same address in that slot;
- **type_mismatches**: bindings wrong by construction: a function name bound to data, a data name bound to code, or a
  declaration that pops another number of argument bytes than the exe function's `ret N` (`_f@N`, `__thiscall` and
  `__stdcall` parameter bytes, `__cdecl` 0; a `static` member declared `__thiscall` takes its first argument in ecx).

Rows whose cause cannot be fixed in our source (a vendor SDK header revision that differs from the exe's, documented
in `BUILD.md`) are listed in `dev/name-splits-exceptions.tsv` (address, decorated name, kind, reason, evidence): they
are left out of the gated counts and printed separately on every run; the list may only shrink (its length is part
of the baseline).

`lint.py --strict` fails when any of the three counts exceeds `dev/name-splits-baseline.json`; `python
tools/link/name_splits.py --check` does the same alone, `--update` lowers the baseline after a fix (it refuses a higher
count), `--tsv FILE` lists every split with its names and the files using each (`<stem>.unproven.tsv` and
`<stem>.types.tsv` beside it). Fix the declaration (the real type, the real name, the one owning
definition); a fold the address library does not know yet goes to `folds.csv` through its owner.

### Recurring link errors

| Diagnostic | Cause | Fix |
|---|---|---|
| `LNK4006` duplicate symbol | a strong function or explicit template specialization is defined in two units | `inline __declspec(noinline)` for COMDAT bodies shared by several units, or one definition in the owning unit |
| `LNK2019` / `LNK2001` unresolved | a helper declared `static` in one unit but called from another, a method in the wrong class or unit, or a library not built | external linkage for cross-unit helpers; move the method after checking the disassembly; build all six libraries |
| daocheck "fills two places" | two functions of one unit emit the same mangled symbol (for example a `reinterpret_cast` wrapper next to the real member) | call the properly typed member |
| `LNK1179` corrupt COMDAT | two unnamed structs in one unit give colliding synthesized copy constructors | name the structs |

Other rules for headers:

- `Messages/Private/MemberFunctionMessageHandler.h` enables general (16-byte) member pointers. A 4-byte
  single-inheritance member-function pointer typedef must be declared above that include.
- `__declspec(noalias)` on a widely used reader is valid only after a full rebuild and link shows no new difference.

## 2. Declaration-count ties

VC8 breaks register-allocation ties with its internal symbol numbering, so a function can compile differently when the
number of declarations seen earlier in its unit changes, whatever those declarations are. A symbol's hash is
`index * 32 mod 2048`, so the outcome is a function of the declaration count modulo 64. Any header edit upstream of the
function can flip it.

Functions known to depend on this are listed in `dev/decl-count-flaky.txt` (`tools/reach_compare.py` reports their
flips as `LOST_FLAKY` instead of `LOST_CLEAN`): `BuildPrimitiveBlueprint` 0x00557590, `GASGlobalContext` 0x0093BF20,
`GFxButtonCharacter` 0x009700C0, `GFxStaticTextCharacter` 0x00943490, and `Store::Store` 0x007ED830 (registered
NONMATCHING). Also affected: `TextureManager::Load` 0x00845D80.

What flips in each case:

- `GASGlobalContext`: the two refcount constants `GFC_REFCOUNT_KEY1` and `GFC_REFCOUNT_KEY2` have equal use counts, so
  which one takes `edi` and which is an immediate is a tie (46 bytes, operands only).
- `GFxButtonCharacter`: one independent load is scheduled one instruction later (4 bytes).
- `GFxStaticTextCharacter`: two independent stack loads swap.
- `Store::Store`: a constant tie for `ebp`.
- `BuildPrimitiveBlueprint`: a 4-byte load swap in the first loop, flipped by any member-count change in `ECString.h`.

### Measuring a window

`python tools/declcount_probe.py <file> <0xADDR> --range 0 64` inserts k dummy declarations at a point (top of file,
after the includes, before the function, inside a header) and checks the function with daocheck; `--remove <file>:<line>`
removes a line instead. Findings:

- The pattern repeats exactly every 64 declarations; between 10 and 40 of the 64 residues match, depending on the
  function.
- Only declarations before the sensitive symbols count. For `Store::Store` that is everything from the top of the unit
  to the end of `Store`'s class body; its own `.cpp` text, its body-less `template <>` lines and later headers do not
  matter. For the Scaleform constructors it is the symbols of the constructor's own header and everything before it;
  declarations after that header have no effect.
- Weights of removals: a namespace-scope function declaration 1, a data member 1, a member function declaration 2, a
  body-less `template <>` of a user template member 2, a body-less `template <>` of a `basic_string` member 13.
- Shared headers move several sensitive functions at once. A change in a header common to `Store::Store`,
  `TextureManager::Load` and `BuildPrimitiveBlueprint` must keep all three inside their windows; measure each again.

### Working rules

- A needed declaration may be paid for by removing a real duplicate or non-original declaration in the include closure
  (two names for one exe function, an out-pointer form beside a by-value form, an unused `HandleMessage_X` beside the
  handler name the exe's RTTI shows). Example: dropping the second declarations of `Find` (0x004CA8D0) and
  `HasExtensionOfThree` (0x004CA910) in `ECFileAccess/Aliases.h` restored two functions that `~Aliases()` had flipped.
- Rare explicit specializations belong in a narrow opt-in header (`ECBase/ECListDirectoryEntry.h`) instead of high-reach
  headers (`Map.h`, `ECBase/ECList.h`, `MessageFactoryRegistry.h`).
- Never pad with dummy or unused declarations, not even as a HACK: the next header edit moves the window again.
- When a real change flips one of these and no duplicate can be removed, register the function NONMATCHING in the same
  change (`AGENTS.md`). `daocheck.py` accepts a registered function that matches again later and only notes it, so the
  registration survives later header edits. Do not register while the function still matches.
- Complete restoration of the original units and headers is what makes these outcomes stable; the count then equals the
  original's by construction.

## 3. The final link

`python tools/link/final_link.py [--force] [--order {none,tu_map,tu_map+comdat}]` links the same plain objects with the
same renaming and binding as the measuring link, using the game's flags and no `/FORCE` unless asked. Outputs in
`build/final/`: `summary.json`, `summary-force.json`, `DragonAge.exe` (with `--force`), `.map`, `.pdb`, `link.log`.
Compare with `python tools/link/pe_compare.py --link-dir build/final --image DragonAge`.

Recipe, all read off the exe's headers:

- Flags: `/OPT:REF /OPT:ICF /LARGEADDRESSAWARE /FIXED:NO /SAFESEH:NO /INCREMENTAL:NO /DEBUG /PDB:DragonAge.pdb
  /OUT:DragonAge.exe`, Windows subsystem 4.00, stack and heap 1 MB / 4 KB, `/ENTRY:WinMainCRTStartup`,
  `/INCLUDE:__load_config_used` (with `/SAFESEH:NO` the linker no longer pulls libcmt's `loadcfg.obj`, which the exe
  has). Without `--force` a link with unresolved symbols writes no image; `--force` adds `/FORCE:MULTIPLE
  /FORCE:UNRESOLVED`.
- Libraries in the exe's import-descriptor order (winmm, netapi32, version, kernel32, user32, gdi32, advapi32, shell32,
  psapi, fmod_event, fmodex, dinput8, d3dx9, d3d9, ws2_32, NxCharacter, NxCooking, PhysXLoader, SpeedTreeRT, binkw32,
  umbra, ole32, oleaut32), then libcmt, libcpmt, the third-party libraries and the remaining system libraries. The
  Windows Server 2003 SP1 Platform SDK `Lib` directory comes first in the library path because its import libraries carry
  the exe's import hints.
- A reference bound to an exe import thunk is left to the import library. Stdcall C imports whose exe name starts with
  `_` (binkw32, two FMOD functions) are written as short import objects with name type NAME (`linklib.import_libs`;
  `lib.exe` cannot take short import objects, so `linklib.write_archive` writes the archive).
- Our own vftables stay ours (`exe_vftables=False`): substituting the exe's tables makes every virtual method
  unreachable for `/OPT:REF`.
- Exports are the exe's table: directives for names the exe does not export are dropped; names no object exports are
  added as `/ALTERNATENAME:<name>=__dao_<address>` with `/EXPORT:<name>`.
- After the link, resources are written with UpdateResource (`rsrc_extract.write_resources`) and ProcessAffinityMask 3
  is set in the load configuration. `___safe_se_handler_table/count` are defined in the gap object as 0 and 4, the
  exe's values.

Source changes the exports need (not done in the final link itself): `GFxLoader` should carry `GEXPORT`; the five
`GAcquireInterface` / `GWaitable` exports the exe serves with one folded function at 0x004137C0 need real definitions in
a GFx file; the `dllexport` on `Graphics::GraphicsCapabilitiesDriver`'s constructor should go.

Without `--force` the link still fails on unresolved symbols, mostly virtual methods that our vftables name and no object
defines (the exe has them ICF-folded), declarations in our sources that differ from the vendors' real headers (Umbra,
SpeedTree, `D3DXMatrixLookAtLH`), and a few STL members. Fix by using the vendors' real headers and the real templates
in those sources. What the resulting image still differs in (sections, imports, load config) is in `docs/image.md`;
function and data placement is in `docs/layout.md`.

### Readiness report and --strict

Every final link writes `build/final/gaps.json`, `gaps_code.tsv` and `gaps_data.tsv`: each reference still bound to an
exe address (an absolute symbol of the gap object), code (.text) or data (other sections), with the exe name and the
linked objects whose relocations refer to it. Calls to such a symbol give LNK2016; data references (DIR32) link
silently and are just as fatal at run time. `--strict` links without `/FORCE` and fails, listing them, while any
remain; a success runs the post-link steps and writes `build/final/DAOrigins.exe`.

## 4. The compiler-produced-code gate

daocheck and the measuring link verify only annotated functions. `python tools/link/codegate.py` measures the rest in one
run, from `code_coverage.py`'s pairing (`build/exe/code_pairs.jsonl`, `code_coverage.json`) and the decisions exefill
makes in `custom_exe.make_plan` (the plan `custom_exe.py build` links); it needs the measurements of `custom_exe.py
extract` (`--refresh` reruns the pairing). It writes `build/exe/codegate.json` and `codegate-lists.json`:

- per kind of code the compiler produced (template instance, deleting destructor, EH funclet and handler stub,
  initializer/atexit, thunk, other C++ function, CRT/library code): functions of ours identical / differs / no exe
  address;
- likely mis-pairings, kept apart and not counted as code errors: one exe address paired with several of ours whose bytes
  differ from each other, and one function of ours with several exe candidates none identical (list in
  `codegate-lists.json`);
- the redirected definitions (our definition differs from the exe's, so the custom exe uses the exe's copy), by category;
- the exe-filled bytes the custom exe needs, code (.text) and data.

`--check` compares with `dev/codegate-baseline.json` and exits 1, listing what got worse: any kind's identical count
dropped, a redirected definition was added, or the needed exe-filled code or data bytes grew. `--update` raises the
baseline to the current numbers (refused while `--check` fails; `--force` overrides). A run takes about 45 s on top of
the measurements.

## 5. The run-time gates: class layout, vftables, initialization order

The per-function check sets address fields aside, so code that matches can still be wrong at run time, and the custom
exe crashes on it. `python tools/link/layoutgate.py` measures three such errors from the plan the custom exe links
(`custom_exe.make_plan`, as the compiler-produced-code gate) and keeps them from getting worse. It writes
`build/exe/layoutgate.json` and one list per gate, `build/exe/gate_layout.tsv`, `gate_vftables.tsv` and
`gate_initorder.tsv` (column `error`: `yes` for an error, `no` for a row listed for information; `--tsv-dir DIR` also
writes them there).

- **layout**: every class our objects instantiate (a constructor or vftable of ours, or an allocation in our code) or
  exe-filled code touches (a method of the class among the live exe pieces). Its header is measured by VC8
  (`header_measure.analyze` on the defining header, cached in `build/exe/layoutgate-probes.json` by the content of
  every file the header includes) and compared with the exe's facts by `header_compare`'s own rules: a contradiction in
  size, minimum size, field offset or width, base offset or element stride is an error, listed by class (the detail says
  when exe-filled code is among the readers). Our objects' own sizes are checked as well: every allocation in our
  objects (`alloc_index`'s scan, run on each object with its relocations applied: `push N; call operator new` and the
  constructor or vftable the pointer reaches) and every deleting destructor of ours that frees a size. A size the exe's
  evidence (allocations, array strides, container arithmetic: `header_gen` `Evidence.sizes`) does not have, or, where
  the exe has no evidence, two sizes for one class among our objects, is an error. A header VC8 cannot compile alone is listed, not counted.
- **vftables**: every vftable our objects emit is matched to the exe's table by the address our matched code binds it
  to, or by its RTTI (type descriptor name and vptr offset of its complete object locator). Each slot's target is
  resolved to an exe address through the bindings the custom exe links by (`__dao_` names, annotated functions, every
  object's learned bindings, the alias table, `code_coverage`'s pairs) and must be the exe's function in that slot; a
  target no binding resolves is compared by its qualified name with the address library's. Errors: a different slot
  count (missing or extra slots), a wrong target, an unverified target, and copies of one vftable in different objects
  whose targets differ (the linker keeps the first). A vftable with no exe counterpart is listed, not counted.
- **initorder**: the custom exe runs the exe's initializer table (exefill keeps it, `.CRT$XCT`), then our initializer
  slots that stay, in link order. For each initializer, the global it constructs (the first writable global its own code
  refers to) and the writable globals its code reaches three calls deep (our code by its relocations, exe-filled code by
  disassembly), as the custom exe binds them (a global of ours, or the exe-filled copy). A global read before the
  initializer that constructs it runs is an error unless the exe runs the two in the same order. An exe table slot that
  runs our initializer, which constructs another global than the exe's initializer does, is an error: the exe's copy is
  never built (two copies of one global, usually a name or type our declaration gets wrong). And for every exe
  initializer of the form `mov ecx, <global>; call <constructor>`, the object it constructs (address, the
  constructor's class, its sizeof from the exe's evidence or the class's measured header) against our definition bound
  to that address: an error when ours starts elsewhere (the address is inside another object of ours), is a
  function-local static (built on first use; the exe builds it at startup), holds fewer bytes than the class, is
  aligned less than a class with `__m128` members needs, or is built again by one of our initializers that still runs.
  `layoutgate.initializer_objects(plan, ctx)` returns these rows for the custom exe's audits (one implementation).

`--check` compares with `dev/layoutgate-baseline.json` and exits 1 when a gate has more errors than the baseline or an
error the baseline does not list. `--update` writes the baseline (refused while `--check` fails; `--force` overrides).
`--gates layout,vftables,initorder` runs a subset. The plan takes about a minute; the first layout run compiles every
header in scope (a few minutes), later runs only the headers whose include closure changed.
