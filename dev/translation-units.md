# Translation units: restoring the original objects

Goal: one `src/` file per original object (`tools/tu_map.py` finds the objects by address range), with its functions in exe
address order, so the compiler emits the object's COMDATs and data in the original order and the link places them as the
exe does. Engine code only. A unit is also where VC8 shares register conventions and inlining knowledge between functions,
so merging files changes code generation in both directions; every step is checked function by function.

## 1. tools/tu_restore.py

- `plan [0xSTART ...|--all]`: per object, the files and annotated functions that make it up, and which move.
- `trial [--late]`: merges each object into a temporary file next to its target, compiles it with daocheck and compares each
  moved function with `build/link/plain/manifest.json`; writes nothing else.
- `restore 0xSTART [--end 0xEND] [--name F] [--late] --check --revert-on-fail`: writes the unit, removes the moved
  functions from their files (a file left without annotations is deleted), daochecks the unit and every file that lost
  functions, and puts everything back if a function that matched no longer does. Rows of `dev/nonmatching.tsv` and
  `dev/hack-matches.tsv` follow their functions.
- `restore --file src/.../X_Rest.cpp` restores every object with functions in X in one step.

The merge cuts each file into scope-tagged pieces: glue (includes, declarations, file-local helpers) and definitions (the
comment run above `// FUNCTION:` to the end of the body, with namespace and `extern "C"` blocks reopened around them). The
preamble is every file's glue before its first function, in the order of their first function, each declaration once;
glue between two functions goes with the next one; functions are sorted by address. Rules:

- `// FLAGS:` and `// TOOLCHAIN:` must agree or the merge is refused. Differing `#define`/`#undef`/`#pragma` switches are
  noted, and the check decides; `#define`-only groups go first.
- A unit takes the name and folder of the file holding most of its functions. Where the exe names the object (a
  `.\X.cpp` log string), that name wins: `DAThreadManager`, `ECWinApp`, `OfferManager`, `DADM`, `FMODInterface`,
  `cexoapp`, `AddInsManager`, `svmachinecommands`, `GameModeDialog`, `GameModeLoading`, `cvirtualmachinecommands`,
  `cambientdialogmanager`, `ccutscene`, `CConversation`, `D3DGraphicsCapabilities`.
- Template code stays in its template file (instantiations, specializations, members of class templates, name-only
  annotations of templates). The original emitted it from headers in each user; placement is the `/ORDER` file's job.
- A namespace-scope global defined in a file that keeps functions stays defined there; the unit declares it `extern`
  (including `T x(0);` forms). A non-inline helper in such glue is refused. File-local helpers are hoisted before their
  first caller; an unannotated copy of a function the unit defines annotated is dropped; `NOMINMAX` goes first where merged
  includes would put `windows.h` before PhysX.
- No holding files. Functions of other objects that sit in the target go to the file of their own object (the existing file
  holding most of its functions, else a new file named for the object: its main class, then its other keys, then
  `<MainClass>_<FirstFunction>.cpp`), never to an address-named or `_Rest` file. A file left without annotated functions is
  deleted, so `*_Rest.cpp` and `0x*.cpp` files only shrink. A unit restored with `--end` records `0xS..0xE` on its first
  line and counts as one object.
- All steps are planned in memory and written together; `--check` covers every file written.

## 2. Gates

- Every function that matched still matches (daocheck on the unit and every file that lost functions); `lint.py --strict`.
- Link gate: `build_objs.py`, `measure_link.py` and `final_link.py --order tu_map+comdat` after a batch. A restore that
  loses template-instance emission (unresolved or duplicate COMDATs) is reverted. Examples that failed this: `Morph`,
  `ModelHierarchyReader`, `GUICommunityFeatures`, `ObjectNodeClothBlueprint`.
- Data-order gate: the per-object count of the data a unit defines that is in exe order must not drop. An object whose data
  order gets worse was grouped wrongly by `tu_map` (it merges same-namespace neighbours at medium confidence) and is split
  along its files again. Example: eight GUI screens merged as `GUIMap.cpp` were probably eight source files.

## 3. What blocks a merge

By cause, from a trial of all multi-file engine objects (about 58% of the objects, 27% of the functions merge by script;
the large objects are the ones with private copies):

- A function defined in two files (header-inline bodies copied into files, `inline` in a header and a file): C2084. Fix: the
  function goes inline in its header once.
- The same name declared differently (private prototypes, `DAT_` declarations, one global typed three ways): C2371, C2040,
  C2556. Fix: one declaration from the real header and one type everywhere (`unsigned int`, `ECString`,
  `Renderer::RenderContext`).
- Private class copies and forward stand-ins that disagree with the real header (`namespace Stub { ... }` beside
  `Stub.h`, `class String` against `namespace String`, `GraphicsDevice` copies for `Eclipse::IGraphicsInternal`):
  header-completion work. Include the real header; `String *` parameters of `ResMan` are `ECString`.
- Per-file `template <>` specialization tricks that the other files' functions see (C2908): find one form that matches in the
  shared unit; often the original had no trick.
- A header's `#error` guard (C1189); `// FLAGS:` that differ (check which is right for the object).
- Merged but losing same-unit inlining: the inline body a file kept so a call inlines becomes the annotated function in
  the merged unit (several `IGraphicsInternal`, `ObjectNode`, `Equipment`, `CNetLayerInternal`, `MeleeRing` functions).
- Not fixable by a source edit: one object where the exe has two copies of a function because `tu_map` grouped two units as
  one (`Vector3::Zero` 0x004D4F10); header-inline bodies that exist so a factory unit can supply a base destructor.

## 4. Explicit-instantiation units

A few units hold annotated explicit instantiations of STL members, so that the link defines what our code calls:
`src/Rendering/ClothVectors.cpp`, `src/Rendering/WStringVector.cpp`, `src/Scripting/EffectMatcherVectorStl.cpp`,
`src/World/MapNoteList.cpp`. They are not original units: callers' headers
declare the members with body-less `template<>` specializations (added while decompiling to keep the calls out of line),
which stops the compiler instantiating them where the original object did. Fold each into its calling unit once those
declarations are replaced by a source shape that gives the same calls (`dev/compiler_tips.md`, "Template members called
out of line"). Where the callers' declarations were deleted or written as `template __declspec(noinline)` in the calling
unit, the calling object defines the member with the exe's bytes. `src/Core/ContainerLinkDefsD.cpp` holds engine template
bodies (`WStringMap`, `DefaultSet`) that belong in their headers out of class.

Done: the two-argument `find_*_of(const wchar_t *, size_type)` at 0x004C1090..0x004C1120 are `ECBase::ECString`'s own
members, defined in `src/Core/ECString.cpp` right after `rfind(wchar_t)` (0x004C1070): their callers keep the string's
address escaped across the call, which a visible stock body does not give, and the exe emits them in ECString's object.
With them declared there every caller matches without any instantiation; `PoolStringFind.cpp` is gone. Headers declare
no std member specializations any more (tools/workgraph.py counts them as dirty); a caller that needs a stock member out
of line instantiates it `template __declspec(noinline)` itself.

## 5. The `Map<int, LocString>` statics

176 dynamic initializers (0x00ACE100..0x00AD4450) build four `Map<int, LocString>` statics per unit in 44 objects (a
LocString in the argument area, then a call to 0x00411280 with `ecx` = the static; atexit thunks call 0x00411340).

- 0x00411280 is `Map<V>::Map(V value) { defaultValue = value; }` out of line (not `__forceinline`). With `LocString`'s six
  real members its implicit assignment is the exe's code, and `static Map<int, LocString> m((LocString()));` compiles to
  the exe's initializer.
- Only in the `InputWord` object (0x00880570..0x0088E690: `InputWord.cpp`, `KeyRecordMap::Get` 0x00880FF0, `Add`
  0x00881C70, `InputMapper::BuildKeyNames` 0x00882680) are the four used: they are the key-text tables (keyboard
  0x00C3B654, mouse +0x38, axis +0x70, gamepad +0xA8). The key is signed (`jge`/`jl` in `find`): `Map<int, LocString>`.
  Everywhere else they are unreferenced copies defined `static` by `InputModes.h` (and `InputModeGroup.h`), included by
  22 of the units that have them. `KeyRecordMap::Get` has the shape of `Map::GetOrDefault` and `Add` of `Map::Insert`.
- Not in the headers yet because (1) `BuildKeyNames`, `Get`, `Add` and the four globals still sit in `InputMapper.cpp`, whose
  `.bss` then mixes two objects: they move to `src/Input/InputWord.cpp`; (2) VC8 orders a unit's `.bss` statics by name
  hash, not definition order, and the exe's order (keyboard, mouse, axis, gamepad in `InputWord`) needs the original
  names. After that `InputModes.h` gets the four statics, `Map(V)` loses `__forceinline` (re-verify all `Map.h`
  includers), and `KeyRecordMap` becomes `Map<int, LocString>` once the address library names the two members.

## 6. Fesl: the library's real classes

The Fesl code (0x0041CAD0..0x00443FC0) was built into the game as a library. Namespace `Fesl`; the game's RTTI shows
`Fesl::FeslDate`, `Fesl::FeslDateTime` (the only Fesl classes with RTTI, so the only `/GR` units), and
`Fesl::ConnectionListener` and `Fesl::AchievementManagerListener` as bases of `OnlineFeatures`.

Evidence used to identify classes:

- Interface and implementation pairs: log strings name `ServiceHubImpl`, `TransactorImpl`, `AllocatorImpl`; each abstract
  interface has a vftable of `_purecall` slots with the deleting destructor last, and its `<Name>Impl` has the same slots
  filled. `Allocator`'s interface vftable (0x00AE1770) is the destructor and six pure slots; `AllocatorImpl` (0x00AE2DD4)
  adds `Allocate` and `Free`, so the global 0x00C1D9E0 is an `AllocatorImpl *`.
- The service registrar's dump (`ServiceRegistrar's Registered Services/Managers:`) and its entries' `Name()` strings (Core
  Services (Chunk, Account, UserManager), GameSummaryService, RankingService, AchievementManager, TelemetryManager); each
  entry's `Initialize` constructs the named objects.
- The TXN command-name tables each service registers (`NuLogin...`, `GetOwnerAchievements...`, `Hello/Ping/Goodbye...`,
  `GetSessionId/StartReport...`, `UpdateStats/GetStats...`) and the tag keys each reader parses.
- Dump headers printed by parameter objects (`TitleInfo:`, `ServerInfo:`, `FrameworkParameters:`).

Classes named: `ServiceHub`/`ServiceHubImpl`, `Transactor`/`TransactorImpl`, the parameter interfaces and implementations
(`TitleInfo`, `ServerInfo`, `FrameworkParameters`, `AchievementManagerParameters`, `AssociationManagerParameters`,
`ClubManagerParameters`, `GameManagerParameters`, `TitleParameters`), `ServiceRegistrar` with its `RegisteredService`
entries, the services (`AccountService`, `ChunkService`, `SystemService`, `GameSummaryService`, `RankingService`,
`TheaterService`), the managers (`AchievementManager`, `UserManager`, `TelemetryManagerImpl`, `ConnectionManager`),
`ConnectionStateMachine` with its `StateHandler`s, `ConnectionSession`, `CriticalSection`, the transports
(`TransactionTransport`, `FeslTransactionTransport`), `PendingTransaction`, `ListenerList`, `HostResolver`,
`AriesConnection`, `TxnPacket` (methods named after the DirtySDK TagField calls: `Clear`, `SetNumber`, `SetString`,
`SetBinary`, `Find`, `Delete`, `GetString`, `GetNumber64`, `Reserve`), `TagFieldReader`, and the readers and records of the
reply formats. Names not shown by the exe are descriptive and carry their evidence in `dev/proposed-names.tsv`.

What the exe says about the original objects:

- Flags: `/O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-` for most files. Groups needing others: the EASTL users
  (`/DEASTL_USER_DEFINED_ALLOCATOR`, mostly `/GS-`: the achievement and user managers' containers), `FeslDate` and
  `FeslDateTime` (`/GR`), and the interface destructors that sit alone (`/Ob2`).
- 0x004216B0..0x004238B0 holds each service's TXN command table followed by that service's reply readers; the services'
  methods and factories sit later (0x00426..0x0042E..). A command table and its service's factory were in different objects:
  merged into one unit, the table's body comes first and VC8 gives the factory different registers (0x0042B8B0), so
  `AccountServiceCommands.cpp` keeps 0x004216B0.
- An interface's deleting destructor (0x0041CB90, 0x0041CBB0, ...) is emitted with the first vftable that uses it; its
  implementation's own destructor folds into it. Under `/Ob1` these destructors appear only in a unit that emits the
  vftables, namely `TitleParametersImpl`'s constructor (0x00429830), which builds every parameter implementation inline
  and holds them by value; its destructor 0x00429940 is the implicit one. Until the constructor is written against the real
  member classes they stay in their own `/Ob2` units.

Findings since (the services, the connection states, the achievement classes):

- No Fesl function has a `/GS` cookie (none of 0x0041CAD0..0x00443FC0 reads `__security_cookie`): the library was built
  `/GS-`. A unit without char-array locals compiles the same either way; units that gain such locals switch to `/GS-`.
- Some objects were built `/Ob2`: an inline function there is expanded at some call sites and called out of line at
  others (the inliner's per-function budget). `StateMachine::~StateMachine` (0x0042C420) is out of line and expanded in
  its scalar deleting destructor; the award's grant (0x0043F2E0) expands `TransactorImpl::FUN_00438470` and the
  definition record's destructor at its last exit but calls 0x00439BC0 on its early returns. Units that only expand a
  destructor give it a local `__forceinline` definition; `/Ob2` units a plain `inline` one.
- `FeslCore.cpp` defines both `TxnPacket` constructors, its destructor and `HasChunks`. VC8 inlines the constructors
  and destructor in the core code below 0x00431000. The connection, achievement and user units call the out-of-line
  bodies at 0x00424420, 0x00424460 and 0x004244C0.
- Virtual slots the exe folds into one body (empty slots, getters of one member, the list collections' Count/At/Find)
  are defined on each class: inline in the header when the body is trivial, or once per class in a unit with the
  annotation on one of them (`Collection.cpp`). An implementation class that sits between an interface and the
  concrete class would emit a vftable the exe does not have (the history and award lists derive straight from
  `Collection<T>` / `NamedCollection<T>` and hold their `eastl::list` themselves).
- Reply handlers go into `MemberCallback` as two-word member pointers under `#pragma pointers_to_members(full_generality,
  multiple_inheritance)`; the listener walks (`ListenerList`) take one-word ones. An overload set is laid out in
  reverse declaration order in the vftable.

The library's objects (w23, restored: `FeslCore.cpp`, `ConnectionManagerImpl.cpp`, `TagArchive.cpp`,
`AchievementManagerImpl.cpp`, `UserManagerImpl.cpp`):

| Object | Range | Evidence |
|---|---|---|
| core | 0x0041CAD0..0x00431160 | `.data` 0x00BF1000..0x00BF1DEC after one `_bad_alloc_Message` marker: TXN tables, `g_plasmaGlobalCrit`, the three static transports, the debug flag (their code order is the reverse of their data order, so separate objects are impossible); `.CRT$XCU` order chunk/location tables, crit, transports |
| connection | 0x00431160..0x00436A50 | starts with its own interface deleting destructors; the core calls forward into it, it calls forward into the user object |
| TagArchive | 0x00436A50..0x00436E80 | called forward only by core functions (framework parameters, tag-field reader) |
| achievement | 0x00436E80..0x00442230 | marker 0x00BF1DFC and its data 0x00BF1E00..0x00BF1E14; core's registration calls its factory forward |
| user | 0x00442230..0x00443FC0 | marker 0x00BF1E18 and the Plasma list names 0x00BF1E1C..; the connection object calls `UpdateUserInfo` forward |

- Every VC8 `<exception>` user defines `static const char *_bad_alloc_Message` in `.data` first: in a non-PCH library each
  object's `.data` run starts with a pointer to "bad allocation". Nine such markers lie in the Fesl `.data`
  (0x00BF1000, 0x00BF1DF0..0x00BF1DFC, 0x00BF1E18, 0x00BF1E2C..0x00BF1E34); three belong to objects whose code
  `/OPT:REF` removed entirely (the matchmaking strings at 0x00BF1E38..).
- Within one object, callees precede callers (1,933 of 2,023 in-band calls go backwards); a forward call to a non-template
  function marks a boundary. Forward calls to `ListenerList` walks and small stubs are ICF keepers, not evidence.
- Flags: the core, connection and achievement objects are `/O2 /Ob2 /GS- /GR- /DEASTL_USER_DEFINED_ALLOCATOR`: every one
  of their files matches under it (FeslDate needs neither `/GR` nor `/EHsc`: the RTTI vftable at 0x00AE8840 is the
  engine's copy, chosen by `select largest`). The user object is `/Ob1` (under `/Ob2` `UserKeySet::Find`/`Insert`
  expand `UserKey::operator<`, which the exe calls).
- In one `/Ob2` unit, header-inline functions must be `inline` again: an ordinary definition earlier in the unit gives
  its callers register knowledge the exe's callers did not have (the service factories keep the object in `edx` across
  the command-table builder; `OnPacket` reuses `ecx`). Members the exe expands at some sites and calls at others are
  plain `inline` (or plain functions); `__forceinline` copies and `inline __declspec(noinline)` forms from the per-class
  files go, except where every exe call site is out of line (`TransactorImpl::FUN_004209F0`).
- So the 0x004216B0 note above is superseded: the command tables are in the core object; the factories' registers came
  from the builders being ordinary functions instead of inline ones.

### Core split audit

The GOG `.text` interval `0x0041CAD0..0x00431160` has no demonstrated internal object boundary. The 13
annotations from other subsystems inside the interval all describe trivial shared bodies with Fesl vftable
references. For example, the `IRoomLayout` accessor at `0x00423E70` returns `this + 0x50` and also appears in
the Fesl vftable slot at `0x00AE338C`. `ServiceHubImpl`'s vftable at `0x00AE4968` similarly references five
folded getters at later game addresses. The late `TxnPacket::GetStatus` body at `0x009601A0` is another shared
getter. The core compiles in debug Bucket A, including its definitions whose folded addresses fall in Bucket B.

The debug routine at `0x0041DF70` writes the byte at `0x00BF1DE8`, while later core routines use the lower
data addresses `0x00BF1084` and `0x00BF1094`. The nine consecutive `.CRT$XCU` slots at
`0x00ADA934..0x00ADA954` initialize the chunk and location commands, the global critical section and the three
transports. The slots for the transports register destructors which reference `0x00BF1DDC`, `0x00BF1DE0` and
`0x00BF1DE4`. The command tables and these globals lie in the same allocation-message run starting at
`0x00BF1000`. The next allocation-message marker is at `0x00BF1DF0`.

`OnlineDatedRecord.cpp` is a Bucket B fragment of the Online code. The constructor in `OnlineFeatures.cpp`
at `0x00486A90` initializes strings at offsets `0x0C` and `0x28` and an image record at `0x50`. The adjacent
destructor at `0x00486B10` destroys those same members in reverse order. The vector cleanup at `0x0048C870`
calls it at `0x0048C885` with `0x94`-byte element stride. Use the canonical `Online::DatedRecord` when
reconciling this annotation in the Online unit.

Open: the connection state handlers' reply code and the state machine core (0x00434..0x00436), the achievement and
user managers' EASTL containers (0x00437..0x00443) and the remaining request builders are still free functions over
private structs in fragment files; each is rewritten as the class's member against the real types and daochecked.

## 7. Proving object boundaries from the exe (tools/tu_bounds.py)

`tools/tu_map.py` infers objects from names and calls; `tools/tu_bounds.py` solves for the boundaries the exe itself
forces, and leaves the rest unknown. Principle: the link appended every object's contribution to every section in one
order, one run per object per section. Constraints (non-COMDAT items only; template statics, type descriptors,
literals, vftables and widely referenced items are exempt):

- Impossible cut (same object): two .data/.bss items, or two EH handler stubs, in the reverse of their owners' code
  order; a custom register convention (callee and callers one file, `tools/link/conventions.py`); one `__FILE__`.
- Forced cut: a /Z7 debug-bucket change, a library change (runs of at most 8 functions between two runs of one
  library are its header code or ICF keepers), a `_bad_alloc_Message` .data run or `__FILE__` window with one free
  position. Two identical copies of a non-template function give a window.

First run (exe GOG 1.05, 33,626 main .text functions): 41 forced cuts (9 debug bucket, 30 library, 2 marker),
6,138 impossible positions (3,445 conventions, 883 `__FILE__`, 1,433 .bss, 377 .data), 27,447 positions with no
constraint. Only 2 runs between forced cuts are proven single objects (two import thunks). Of tu_map's 1,626 cuts, 84
sit at impossible positions. Held-out checks: no disagreement; the outer cuts
agree where forced (0x00401000, 0x0041CAD0, 0x00443FC0, 0x00A454D0); every inner known cut is
unconstrained by the exe evidence the solve reads (CNetLayer's came from /EHs and file blocks, Fesl's from marker
counts and call direction, CCTrigger's and ScriptCommand's from class interleaving). Not exempt from error: an
extern global used by one function of another object reads as that object's item; initializer slots are therefore
not used as proofs (their owners come from the globals' first users).

Since (309d988091): a member of a ledger global is that global's item, and a window left without a free position
refutes the data proofs that closed it: 5,615 impossible (.bss 1,433 -> 910). The forced cuts depend on tu_map's name
classifier (`neutral()`; without it 191 instead of 41), so new same-object kinds are validated against them only as
one check among several.

### Exe-derived evidence kinds, round 2 (tc15/tu_evidence)

Every candidate kind is a set of same-object claims (lo, hi) checked by `Solve.same_object_check` before use:
contradicted by a debug-bucket edge or library change inside, a held-out known cut inside (`HELD_OUT`: Fesl,
CNetLayer, CCTrigger, LookAt/PartConfig, ScriptCommand, DAThreadManager), users of two `__FILE__` strings inside, or a
window that must hold a cut (markers, `__FILE__` pairs, identical copies) left without a free position. A kind with any
contradiction is not applied; `python tools/tu_bounds.py --evidence` measures the rejected ones again
(build/tu/evidence.json).

Fix first: the `.data` region ended at the section's file-aligned raw size, so the first .bss globals
(0x00C1D024..0x00C1E000, ECDynArray `s_default`s and the first objects' dynamic statics) were read as .data. It now
ends at the last initialized byte. No proof changed; one more marker window (0x00A6DDB0..0x00A6E4E0) became valid.

Adopted, **exact-owner section order** (`Solve.order_merges`). Items whose object is certain, not read from users: a
dynamic initializer (.text$yc) is its object's own code; an atexit thunk (.text$yd) or EH handler stub (.text$x)
referenced by exactly one function was compiled with it (a COMDAT function's thunk and stub are its first definer's,
like the function); the static a thunk destroys (`mov ecx, offset x; jmp ~X`) is defined by the thunk's unit. Every
section is laid out in the one object order, so `owner(item) <= owner(next item)` along .text$yc, .text$yd, .text$x,
.bss and .data, and `F <= next F` along main .text. A strongly connected component of these relations is one object;
one holding main functions F1 < F2 makes every position between them impossible. The cycles close because inside an
object the thunks and the statics are not in code order (thunks: 43 out-of-code-order pairs; .bss/.data statics in
name-hash/definition order).
- Owned items 5,773 (3,762 EH stubs of main functions, 23 of initializers; 444 thunks of main functions, 594 of
  initializers; 950 destroyed statics). 25 cycles, 0 contradictions, 1,837 positions not covered by code proofs,
  net +1,572 impossible. Of these the stubs and thunks alone give 624, the .text$yc order 37 more, the statics 911.
- Held-out: ScriptCommandCore+ScriptCommand (0x0064DC00..0x00679670) goes from 699 to 130 of 700 positions
  unconstrained, all inside it; no claim crosses a held-out cut. EA 1.05: the 41 mappable thunk inversions recur
  (their functions' thunks are out of code order there too).
- Multi-file cycles (leads for restoration, not moves): 0x0062F410..0x006334F0 (CCParty.cpp 88, CCCreature.cpp 6,
  PartyTacticEntry.cpp 1), 0x0069FDB0..0x006C1E30 (CCCreature.cpp 475, DefaultSet_CCCreature.cpp 2),
  0x00616B80..0x00616C70 (LoadGameMessage.cpp 4, CameraRig.cpp 1).
- Residual risk, not seen: a COMDAT function whose thunk was kept from an earlier object whose referencing code was
  then removed (the thunk would sit in another run than the function).

Rejected (each contradicted; numbers from `--evidence`):
- **Inlining / callee body visible.** Under /Ob1 only `inline` functions are expanded, and a header-inline body is
  visible in every unit, so an inlined (or register-knowledge) callee proves nothing about units unless its body was
  visible in one unit only, which the exe cannot show: the only unfolded identical copies are EH-bearing header
  COMDATs split by the /Z7 buckets (the bucket table is derived from them), not statics. Measured with the same fact
  read from register use (a caller relying on its callee keeping ecx): 217 claims, contradicted by 63 bucket edges,
  72 library changes, 86 held-out cuts, 72 `__FILE__` pairs, 92 windows.
- **.CRT$XCU blocks.** 3,098 slots: 713 live, 2,385 zero, 179 live runs. The live slots are in exactly .text$yc order
  (0 out of order), so the initializer order is already in the adopted kind; a zero slot has no owner, and a live slot
  after zeros may be a template static's slot of the same object (its first definer), so zero runs do not delimit
  objects (Fesl core's nine slots share one live run with Scaleform's and the renderer's).
- **tools/emit_order.py**: it compiles our sources (the c1 list comes from our units' `cl /E`); not exe evidence.
- **Private copies of read-only data** (duplicated .rdata contents, strings and code-pointer tables excluded, the
  most-used copy of each value dropped as a possible pooled literal): scalars 32 claims, other 6, both contradicted
  (`__FILE__` pairs, held-out cuts, windows): extern globals with equal values (`g_lineOfSightEyeHeight` used by
  ScriptCommand and ClientScriptCommand, `g_invalidTeamId`) read like per-unit copies. **Replicated header statics**
  (initializers identical but for their own global): 10 claims, contradicted (a generic zeroing initializer shared by
  unrelated globals).
- **String pool / float pools**: under /GF every literal is a COMDAT (no code-referenced string in .data); `__real`
  constants are pooled (the most-used copy of each value spans many objects).
- **Compile switches per function**: all 7,948 EH FuncInfos are version 0x19930522 with EHFlags 1 except
  LogitechLCD's 26 (EHFlags 0, already a library); every EH stub checks the EH cookie; 0 switches inside a library
  run. Function alignment differs only for catch funclets, CRT and import thunks. `_ftol2` vs `_ftol2_sse` is the
  64- vs 32-bit conversion, not a flag.

Totals now: 33,625 positions; 7,187 impossible (conventions 3,445, `__FILE__` 883, order 1,837, .data 377, .bss 645);
41 forced (9 debug bucket, 30 library, 2 marker); 26,398 unconstrained; 3 conflicts (CRT, unchanged). PROVEN objects
(both ends forced, no free position inside) still 2. Maximal runs of adjacent functions with every position between
them impossible: 131 runs of 2+ functions holding 7,318 functions (was 111 / 5,726), largest 765.

## 8. File statics

A global whose users only match when it is a file `static` had internal linkage, so every function that references it
was compiled in one object; and since the link lays each object's code out as one run, so was every function between
them in exe order. VC8 knows that no pointer store and no external call can reach a `static` whose address is never
taken (binding it to a reference parameter of an inline helper takes it), and schedules its loads and stores
accordingly; as an `extern` the same source keeps them in program order.

- `g_randomState` 0x00C31994: its 28 references lie in nine functions 0x0053DEF0..0x005405E0 (RandomUnitFloat,
  RandomSignedUnitFloat, RandomBelow, the four spawn-volume `Sample`s, `ObjectNodeEmitter::Birth` and `SpawnSplat`).
  `SpawnSplat` issues the state store after the `imul` with the blueprint load before it only when the state is the
  unit's `static`: as an `extern` it stays 10 bytes off at every declaration count. The unit is
  `src/Rendering/AgeMapKey.cpp` (0x0053DEF0 on, with the functions between: `Vector3::RotateAboutAxis`,
  `EmitterParameters`'s constructor, `Splat::Splat`, `EmitterUpdateTask::Execute`); `SpawnVolumeSphere.cpp` and
  `EmitterParameters.cpp` are gone. `RandomUnitFloat` is `inline` there: `SpawnVolumeSphere::Sample` expands it and
  `ComputeSpawnCount` calls it, which emits the out-of-line copy the other objects call. Functions before 0x0053DEF0
  (`ObjectNodeEmitter.cpp`) are not proven to belong to it. The annotation for `Math::PointUA4f::Scaled`
  (0x0053DEC0) is in `AgeMapKey.cpp` because `FillSplats` calls it at 0x0054025D and emits the shared COMDAT.
  This does not establish an earlier boundary for the file. The sprite and animation units also use the header
  definition. In particular, VC8 needs to see the body when compiling `SampleVector4Track` (0x00811B20)
  to reproduce the stack layout for the two returned values at 0x00811B93 and 0x00811BBB.
  The spawn-volume samples that copy the state into a local
  (`unsigned st = g_randomState; ... g_randomState = st;`) keep that form: the exe holds the state in a register across
  out-of-line calls, which VC8 does not do for a global, static or not.

Scan for more (2026-12-08, `build/tu/scan.pickle` data references): 730 `.data`/`.bss` globals are referenced from
annotated functions in two or more files. Leaving out class statics and message `s_classInfo`/`s_guard` (external by
C++ rules), initializer and third-party users, and windows that cross a forced cut, about 20 engine globals have all
their users within 0x40000 bytes. Only a user that does not match as an `extern` (NONMATCHING, a HACK, a `volatile` or
barrier) can prove internal linkage; four such were compiled both ways and none matches only as a `static`:
`g_scaleformVertexCacheEnabled` (GDynamicVertexStream::PrepareIndexedPrimitive 0x00A26A70 matches as `extern` and
differs by 51 bytes as `static`, so it is external), `g_treeColorLevelTint` (SpeedTreeModel::UpdateShaderConstants
0x00530DB0: same bytes both ways, its `volatile` is needed either way), `g_mmhExtension` (PHYLoader::ReadPHYRoot
0x0058BB90 differs as a `static`; the static's own initializer changes the frame, so this is not evidence) and
`g_particleStandardVertexPool` (ObjectNodeEmitterSpriteLinked's two NONMATCHING `Fill`s stay 1,243 bytes off).
`g_defaultLightSlot` (LightList::ChooseFor's HACK) has its address taken in its unit, so `static` cannot change its
aliasing.

## 9. The EA build's link order (tools/tu_bounds.py --ea)

The EA 1.05 build links the same objects (rebuilt with a few source changes) in another order; the address library's
`ea-1.05` column places 33,625 of the 33,626 main `.text` functions there. In each build an object's code is one run,
its ordinary functions keep their order up to local reorders, and a pick-any COMDAT (header inline, template instance,
compiler-made member) or ICF survivor sits in whichever object needed it first in that build's order. `--ea` runs the
solve, then `ea_order`, and writes only `build/tu/ea_order.json`; its cuts are reported, not added to the solve.

- Anchors: functions with a one-to-one EA address, no EA note in the address library (`ambiguous`, `shared`,
  `changed`), no fold at their GOG address, and not `neutral()` (24,093 of 33,626).
- **Same object: nothing.** Functions that are neighbours in both builds (1,777 co-runs) can be one object's end and
  the next one's start: the EA order keeps most object neighbours. Of the 17 held-out cuts only CNetLayer's end
  (0x00A454D0) is an EA breakpoint. So keeping the same neighbours in both builds is no evidence that two functions
  share an object; only a cut can be read.
- **Cut (separation).** At a breakpoint (anchors i, i+1 not neighbours in EA) the reconnection distance is the
  smallest `max(dl + 1, dr, |EA rank(R) - EA rank(L)|)` over L = anchor i - dl and R = anchor i + dr. Were the two
  sides one object, its ordinary functions next to the breakpoint would lie within (moved COMDATs + local reorder)
  places of each other in both orders. A distance above the window W (default 16 anchors) is a cut, provided no
  object holds more than W anchors of moved COMDATs or reordered functions at one place in either build. Separations
  at most W anchors apart form one window `(lo, hi]` holding at least one cut; the functions inside (moved COMDATs,
  small objects) are not assigned.
- **Calibration, checked each run (`valid`).** Every breakpoint the solve proves inside one object (all positions
  impossible) or that lies inside a held-out object must have a distance below W (largest measured: 8, the PhysX
  shape descriptors' `isValid` and a Gff4 inline among OnlineFeatures' functions; ScriptCommand's message classes 7),
  no window may lie inside a held-out object, and every window must keep a free position in the solve. W = 8 fails
  the first check; from W = 12 to 48 nothing contradicts (173 to 66 windows).
- Moves the two builds show at one place: header-inline message classes (`TakeScreenshotMessage`'s six members leave
  ScriptCommand in EA), Math and Gff4 header inlines (eleven sit between ShadowMaps::ReleaseCommander and
  Partition::Reset here and elsewhere in EA: distance 13, which W = 12 would read as a cut), and short reorders inside
  one object (ScriptCommand's SCREENSHOT pair, CCTrigger's deleting destructors). This is why a single breakpoint, a
  reversed pair or a far function between two neighbours in EA is not a cut by itself.
- Not used: data and EH items (their order follows the functions'), alignment and byte distances (ranks only), library
  code (Scaleform, FaceFX, Fesl, DirtySDK keep their object order, so EA adds almost nothing there).

Output per window: the window, its exact flag (one position), margin (smallest distance in it), the last anchor before
and first after with their EA addresses and the nearest annotated functions' files (`one_file_across`: a file that
holds both sides), the EA anchors between the sides, whether tu_map or a forced cut has a cut inside. `--ea-at ADDR`
prints an address's GOG/EA neighbourhood with the distance at each breakpoint.

### Helpers at the start of a neighbouring object

The ranges in the generated file headers can include neutral functions from the next object. Check the first callers
before moving these functions. Two examples can be inspected with
`python tools/tu_bounds.py --ea --ea-at 0x0068CAE0 0x004B1C80`.

- Keep `Conversation::GetResRef` (0x0068CAE0) and `Quaternion::Normalize` (0x0068CB00) in
  `GameModeDialog.cpp`. The last `CCArea::Clone` adjuster returns at 0x0068CAD1, followed by INT3 fill. No direct
  call from the area code targets either helper. Seven of the getter's ten direct calls are in the dialog code,
  starting at 0x0068DA1B. The first direct call to `Normalize` is also there, at 0x0068D576. The EA build emits
  `Normalize` elsewhere, so the choice of translation unit for this inline body is specific to the GOG build.
- Keep `OnlineFeatures::GetSku` (0x004B1C80) with `HttpRequest.cpp`. Its only two direct calls, at 0x004B20A8 and
  0x004B20FE, are in `Online::HttpRequest::AddDefaultParameters`. In EA the getter at 0x0088C750 immediately precedes
  `BuildHeaders` at 0x0088C780, followed by `BuildQueryString` and `AddDefaultParameters` in the same order as GOG.
