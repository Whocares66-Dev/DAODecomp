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
- The core units (below 0x00431000) expand `TxnPacket`'s constructors and destructor inline; the connection, achievement
  and user units call 0x00424420/0x00424460/0x004244C0. `Fesl/TxnPacketInline.h` holds the inline definitions.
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

Not done: inlining of non-inline functions as a same-unit proof (needs our sources' inline/non-inline knowledge),
.CRT$XCU unit-block parsing (k live, k zeros per template static) as a per-object item, and `tools/emit_order.py`
as supporting evidence.
