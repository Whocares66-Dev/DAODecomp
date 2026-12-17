# Linking: the measuring link, the pure link, and declaration-count ties

## 1. The measuring link

`tools/link/build_objs.py` and `tools/link/measure_link.py` check that every translation unit builds and links as one
program.

1. `build_objs.py --set plain` compiles every `.cpp` in `src/` with VC8 SP1 and its own flags (or its `// FLAGS:`
   override) into `build/link/plain/objs/`, and caches each object's `daocheck.py` symbol-to-address bindings in
   `build/link/plain/manifest.json` (deduplicated once per unit to avoid O(N²) bloat).
2. `linklib.py` renames each object's proven references and definitions to one canonical symbol per address
   (`__dao_<address>`), so the objects agree with each other.
3. Link inputs: all `src/` objects (including decompiled `src/ThirdParty_LogitechLCD`), the KB971090 CRT
   (`libcmt.lib`, `libcpmt.lib`), the five built open-source libraries in `third_party/built/` (`nxustream2`,
   `expat`, `libjpeg`, `zlib`, `tinyxml`), the Windows, DirectX and PhysX libraries, import libraries made from the
   exe's import table, and a gap object that supplies addresses no source defines yet. Git worktrees share the main
   checkout's `third_party/built/`.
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
  us; or our definitions of all the names are identical as the linker compares them: bytes and relocation targets),
  pooled read-only constants (`??_C@` string literals, `__real@`, `__xmm@`, `$SG`, identical vbtables `??_8`) and a
  function's exception tables. Never two declarations of one function (the same qualified name with other parameter,
  return or access decoration), never a writable variable (`.data`, `.bss`, `.tls`);
- **undefined name**: a name bound to the address that no object or library defines while another name for it is
  defined (the reference reaches the exe's copy, not ours);
- **several addresses**: a writable variable's name bound to more than one exe address (one variable of ours standing
  for several per-unit statics or template statics of the exe).

The same tool checks the bindings themselves (one wrong address needs no split):

- **unproven_refs**: names our objects reference that no object or library defines, bound without proof: by the
  address library's name only, a parameter-shape guess, or a placeholder name. A name is proven when some object's
  matched function relocates to it (daocheck's learned bindings), or when it fills a slot of a vftable or other
  initialized data of ours that matched code binds to an exe address and the exe holds the same address in that slot;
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

A unit's static variables (a file-scope `static`, a function's local static: writable, internal linkage) are bound
by `daocheck.py` by their own evidence, never by their offset from another symbol of their section: first the
static's annotated dynamic initializer or atexit destructor (the exe's function at that address constructs or
destroys exactly that object), else its first reference. Every other reference must reach the same address, two
statics may not share one address, and the address library's name is checked. VC8 orders a unit's `.bss` and `.data`
in an order of its own, not definition order (the same four key text maps lie in different orders in different
units of the exe: it depends on the unit's other names), so while some names are placeholders our order differs from
the exe's although each reference is right. Read-only statics (EH tables, which the linker folds), labels and
section symbols stay bound relative to their section.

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
  body-less `template <>` of a user template member 2, a body-less `template <>` of a `basic_string` member 13, a
  `typedef char X[cond ? 1 : -1];` layout assertion 2 (measured on `InputMapper::Dispatch`: 20 of them inserted in
  `InputMapper.h` move it like 40 function declarations; 31 at the end of the unit's includes move it like none or an
  even number).
- The layout assertions are the largest set of declarations the original never had: about 560 of them precede
  `Store::Store`, 920 `ForScript_PreloadCharGen`, 1300 `CCCreature::ReapplyGoreThreshold`. Unused helpers, externs and
  private prototypes in the units are the next set.
- The window depends on where the declarations are added: `InputMapper::Dispatch` matches for 4-33 fewer declarations
  in `InputMapper.h` or after `Input/DeviceStates.h`, for 1-27 fewer at the top of the unit, and only for 33 fewer after
  the unit's last `#include`. Measure at the position of the change (`--at FILE.h:L`, `--at include:N`).
- Shared headers move several sensitive functions at once. A change in a header common to `Store::Store`,
  `TextureManager::Load` and `BuildPrimitiveBlueprint` must keep all three inside their windows; measure each again.

- The full table of what counts and how much (parameters, implicit members, inline bodies and their locals, repeated
  declarations; macros and namespaces count nothing) is in `dev/compiler_tips.md`, "What the declaration count counts".
- In a unit that opens with its project PCH, probe after the PCH line (`--at top` does): text in front of it turns the
  PCH off, and the same unit then sits 6 to 50 declarations away (a constant per PCH).
- `--at all-includes` (with `--expand N`) names the header holding a tie's symbols: the window changes at that
  include and nowhere else. A tie that matches for every k after the last include depends on header symbols only.

### Working rules

- A needed declaration may be paid for by removing a real duplicate or non-original declaration in the include closure
  (two names for one exe function, an out-pointer form beside a by-value form, an unused `HandleMessage_X` beside the
  handler name the exe's RTTI shows). Example: dropping the second declarations of `Find` (0x004CA8D0) and
  `HasExtensionOfThree` (0x004CA910) in `ECFileAccess/Aliases.h` restored two functions that `~Aliases()` had flipped.
- Keep the primary template in one header and declare type-specific members where the type is defined
  (`ECFileAccess/DirectoryEntry.h` declares the list constructor and destructor specializations for directory
  entries). When a new member of a widely included template moves these ties, look for a member of the same template
  that duplicates another one and merge the two: `ECList::ValueOrDefault` weighs 8 declarations and went in together
  with the removal of the cursor form of `front`, whose body was `GetFirst`'s.
- Never pad with dummy or unused declarations, not even as a HACK: the next header edit moves the window again.
- When a real change flips one of these and no duplicate can be removed, register the function NONMATCHING in the same
  change (`AGENTS.md`). `daocheck.py` accepts a registered function that matches again later and only notes it, so the
  registration survives later header edits. Do not register while the function still matches.
- Complete restoration of the original units and headers is what makes these outcomes stable; the count then equals the
  original's by construction.

## 3. The pure VC8 link

`python tools/link/pure_link.py [--out DIR] [--order {auto,tu_map+comdat,tu_map,none}] [--no-members] [--no-post] [--jobs N] [--stage DIR]`
links the unmodified plain compiler objects (`build/link/plain/objs/`) directly with real VC8 `link.exe` into
`build/pure-exe/DAOrigins.exe` — **zero `/FORCE`, zero `/ALTERNATENAME`, zero COFF rewriting, zero gap/exefill objects**.

Recipe, mirroring the original exe's headers:

- Flags: `/OPT:REF /OPT:ICF /LARGEADDRESSAWARE /FIXED:NO /INCREMENTAL:NO /DEBUG /PDB:DAOrigins.pdb /OUT:DAOrigins.exe`,
  Windows subsystem 4.00, stack and heap 1 MB / 4 KB, `/ENTRY:WinMainCRTStartup`, `/INCLUDE:__load_config_used`,
  `/NODEFAULTLIB:libc`, `/NODEFAULTLIB:msvcrt`.
  Plain `/OPT:ICF` folds to a fixed point; `/OPT:ICF=1`, `=2`, `=3` and `=10` give a byte-identical `.text`. What decides
  a fold beyond the bytes is which copy link.exe keeps (the first definer in link order) and its debug bucket
  (`dev/order-icf-audit.md`, "ICF iterations"; `dev/icf-kept-copy-buckets.tsv`).
- Export module name: because the output is named `DAOrigins.exe` while the original PE export directory records
  `DragonAge.exe`, `pure_link.py` writes a 1-line `module.def` (`NAME "DragonAge.exe"`) and passes `/DEF:` + `/IGNORE:4070`.
- Libraries in the exe's import-descriptor order (`linklib.final_library_order`): winmm, netapi32, version, kernel32,
  user32, gdi32, advapi32, shell32, psapi, fmod_event, fmodex, dinput8, d3dx9, d3d9, ws2_32, NxCharacter, NxCooking,
  PhysXLoader, SpeedTreeRT, binkw32, umbra, ole32, oleaut32, then the five built third-party static libraries and
  remaining system libraries. The Windows Server 2003 SP1 Platform SDK `Lib` directory comes first in `/LIBPATH` so
  import hints match the exe. Stdcall C imports whose exe name starts with `_` (binkw32, two FMOD functions) are built
  as COFF short import objects (`linklib.import_libs`).
- Layout ordering (`--order tu_map+comdat`, default when `manifest.json` exists):
  1. Objects are ordered by their primary `.text` cluster address (`layout.smart_object_order`).
  2. Unmodified library `.obj` members (`libmembers.place`) are extracted from `libcmt`, `libcpmt`, and the third-party
     static libraries at their exe ranges (filtered to avoid LNK2005 collisions) so CRT and library `.text` land at
     their original ranges instead of at the end of `.text`.
  3. `layout.pure_order_file` generates `/ORDER:@order.txt` (with `/IGNORE:4037`) for proven/annotated external `.text`
     COMDATs grouped by `/OPT:ICF` fold classes (omitting unproven/demoted tail COMDATs, which `link.exe` places after
     all listed symbols in object order).
  4. `/INCLUDE:<sym>` keeps external annotated functions alive under `/OPT:REF` (~285 annotated functions currently
     have no direct caller yet and would otherwise be stripped).
- Post-link (`post_link`): writes the Windows resources using `UpdateResource` (`tools/rsrc_extract.py`, which produces
  the exe's exact `.rsrc` layout rather than `cvtres`) and sets `ProcessAffinityMask = 3` in the load configuration.
- Image audit (`audit_image`): verifies zero `__dao_` symbols, zero unconditional recursion cycles in `.text`, and zero
  non-owning `ECDynArray<T>::~ECDynArray` destructors calling `DeleteAll`/`DestroyAll`.

Compare the pure image against `DAOrigins.exe` with:
- `python tools/link/pe_compare.py` (headers, sections, imports, exports, resources, TLS, load config, debug, entry)
- `python tools/link/layout.py` (exact VAs, constant-displacement runs, order breaks, data order)
- `python tools/link/pure_diff.py` (transitive whole-binary instruction/vftable diff of annotated and unannotated COMDATs)

## 4. Whole-program gates (`gate_all.py`)

`python tools/link/gate_all.py [--jobs N] [--skip ...]` runs all six verification gates from a worktree root:

1. `build_objs` (`tools/link/build_objs.py --set plain --jobs N`): compiles all `src/` units incrementally (sharing
   `build/objcache` across worktrees) and writes compacted `build/link/plain/manifest.json`.
2. `pure_link` (`tools/link/pure_link.py --jobs N`): links unmodified plain objects via real VC8 `link.exe` and runs
   post-link + `audit_image`.
3. `measure_link` (`tools/link/measure_link.py plain --jobs N --strict`): verifies every annotated function is
   byte-identical (or registered NONMATCHING), with zero duplicate symbols and zero corrupt objects.
4. `lint` (`tools/lint.py --strict`): enforces zero hard violations, zero stand-ins, valid HACK/NONMATCHING registers,
   and `name_splits` baseline compliance.
5. `name_splits` (`tools/link/name_splits.py --check`): verifies `name_splits`, `unproven_refs`, and `type_mismatches`
   against `dev/name-splits-baseline.json`.
6. `comdat_gate` (`tools/link/comdat_gate.py --check`): prevents silent linker ODR / COMDAT collisions and reverse code
   name-splits against `dev/comdat-gate-baseline.json`.
