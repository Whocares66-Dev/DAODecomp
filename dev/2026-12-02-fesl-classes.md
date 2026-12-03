# Fesl: the library's real classes (2026-12-02)

Claude Opus 5.5, branch claude/other-exe-consFesl. The Fesl code (0x0041CAD0..0x00443FC0, about 1,250 functions, 1,132
annotated) sat in 221 files: `Fesl_block_*`, `Fesl_unit_*` and `FeslUnknown_<addr>.cpp` fragments, classes named after
an address, and 1,174 file-private struct definitions in 91 files. This note records how the classes were identified
and what each one is.

## Evidence

- RTTI exists only for `Fesl::FeslDate` and `Fesl::FeslDateTime` (their unit was /GR). The game's own RTTI names two
  more: OnlineFeatures derives from `Fesl::ConnectionListener` (27 slots) and `Fesl::AchievementManagerListener`
  (14 slots). So the library's namespace is `Fesl` and its listener interfaces are called `...Listener`.
- Interface / implementation pairs. The exe logs `ServiceHubImpl::Idle starved`, `TransactorImpl::Nonblock exceeded
  max payload size`, `AllocatorImpl::Init` and `Cannot call Fesl::Debug::Init without first calling
  Fesl::Allocator::Init`: the public API is a set of abstract classes (`Fesl::Allocator`, `Fesl::Debug`, ...) with
  static entry points, implemented by `<Name>Impl` classes. Every such interface has a vftable of `_purecall` slots
  with the deleting destructor last; the implementation's vftable has the same slots filled.
- The service registrar (`ServiceRegistrar's Registered Services/Managers:`) and its entries' `Name()` strings:
  "Core Services (Chunk, Account, UserManager)", "GameSummaryService", "RankingService", "AchievementManager",
  "TelemetryManager". Each entry's `Initialize` constructs the named objects, which ties the names to constructors
  (core: 0x00427400 system service, 0x00426DE0 chunk service, 0x0042B8B0 account service, 0x00443550 user manager;
  0x00427DB0 game summary; 0x00428870 ranking; 0x00426140 + 0x004405D0 achievement service and manager;
  0x00428A90 telemetry manager).
- The TXN name tables each service registers (0x004216B0 NuLogin..., 0x00421E40 GetOwnerAchievements...,
  0x00422740 Hello/Ping/Goodbye..., 0x00422F20 GetSessionId/StartReport..., 0x004231C0 UpdateStats/GetStats...) and
  the tag keys each reader parses (`countryList.%d.ISOCode`, `errorContainer.%d.fieldName`, ...).
- Dump headers printed by the parameter objects (`  TitleInfo:`, `  ServerInfo:`, `  FrameworkParameters:`, ...).

Names not shown by the exe are descriptive and listed with their evidence in dev/proposed-names.tsv (per function).

## Classes named (placeholder -> name)

| was | class | evidence |
|---|---|---|
| FeslUnknown_0041CB50 | ServiceHub | interface of the exe-named ServiceHubImpl (vftable 0x00AE1710) |
| FeslUnknown_00423180 | Transactor | interface of the exe-named TransactorImpl (0x00AE1B54) |
| FeslUnknown_0041CB90, TitleInfo | TitleInfo, TitleInfoImpl | interface 0x00AE1790, implementation 0x00AE3310 |
| FeslUnknown_00423E80, ServerInfo | ServerInfo, ServerInfoImpl | 0x00AE17E8 / 0x00AE3368 |
| FeslUnknown_0041CBB0, FrameworkParameters | FrameworkParameters, ...Impl | 0x00AE1838 / 0x00AE33B8 |
| FeslUnknown_0041CBD0, AchievementManagerParameters | AchievementManagerParameters, ...Impl | 0x00AE1880 / 0x00AE3400 |
| FeslUnknown_0041CBF0, AssociationManagerParameters | AssociationManagerParameters, ...Impl | 0x00AE1890 / 0x00AE3410 |
| FeslUnknown_0041CC10, ClubManagerParameters | ClubManagerParameters, ...Impl | 0x00AE18A4 / 0x00AE226C |
| FeslUnknown_004240A0, GameManagerParameters | GameManagerParameters, ...Impl | 0x00AE18C0 / 0x00AE3428 |
| FeslUnknown_0041CC50, TitleParameters | TitleParameters, TitleParametersImpl | 0x00AE1948 / 0x00AE40E8 |
| FeslUnknown_0041F450 | ServiceRegistrar | its dump string |
| FeslUnknown_00421610 | RegisteredService | base of the registrar entries (0x00AE1988) |
| FeslUnknown_0041F700/7B0/7F0/830/890 | CoreServices-, GameSummaryService-, RankingService-, AchievementManager-, TelemetryManagerRegistration | their Name() strings |
| FeslUnknown_00428460 | AccountService | Nu* TXN table, core services ("Account") |
| FeslUnknown_00426DE0 | ChunkService | GetNextChunk / ExpireAllChunks, core services ("Chunk") |
| FeslUnknown_00427090 | SystemService | Hello / Ping / Goodbye / MemCheck TXN table |
| FeslUnknown_004278D0 | GameSummaryService | GetSessionId / StartReport TXN table, its registration |
| FeslUnknown_00428480 | RankingService | UpdateStats / GetRankedStats TXN table, its registration |
| FeslUnknown_00428B40 | TheaterService | theater protocol requests (LID/GID/JOIN/RESERVE-HOST) |
| FeslUnknown_00437600, _00437630 | AchievementManager, AchievementManagerImpl | interface 0x00AE55F0, 0x110-byte manager 0x00AE57B0 |
| FeslUnknown_00442550, _00442710 | UserManager, UserManagerImpl | interface 0x00AE5960, 0x130-byte manager 0x00AE59E8 |
| FeslUnknown_0041E4B0 | TelemetryManagerImpl | created by the TelemetryManager registration |
| FeslUnknown_004311A0, _00431810 | ConnectionManager, ConnectionManagerImpl | interface 0x00AE4B88; AddConnectionListener etc.; "ConnMgr:" log |
| FeslUnknown_00431AA0 | ConnectionStateMachine | registers the 19 state handlers (0x00432E20) |
| FeslUnknown_004311C0 | StateHandler | base of the state handlers (0x00AE4C0C) |
| FeslUnknown_00435070 | ConnectionSession | the dispatcher's 0x930-byte session |
| FeslUnknown_0041E810 | CriticalSection | Enter / TryEnter / Leave |
| FeslUnknown_0041E290, _00420A30, _00425230 | TransactionTransport, Theater-, FeslTransactionTransport | the transactors' transports |
| FeslUnknown_00422640 | PendingTransaction | TransactorImpl's transaction record |
| FeslUnknown_00433210 | ListenerList | listener array walked with a member callback |
| FeslUnknown_004231A0, _00427EC0 | HostResolver, HostResolverImpl | Lookup(host, port, callbacks); default/override hosts |
| FeslUnknown_00426A80 | AriesConnection | sends Aries packets to "fesl.ea.com" |
| FeslUnknown_0041F960 | TxnPacket | the tag-field transaction packet ("TXN") |
| FeslUnknown_0041D1C0 | TagFieldReader | typed getters by key (0x00AE1A28) |
| FeslUnknown_00421930/970/A30/AE0/D00, _004223B0, _00423400, _00422230 | CountryList-, ErrorContainer-, NameList-, PersonaList-, UserInfoList-, ExceptionList-Reader, StatsReader, NextChunkReader | the keys they read |
| FeslUnknown_0041CC90, _0041CCF0, _00421B90, _00422280, _004229A0, _004230A0, _004227E0, _00421F70, _00422100, _00421D40 | UserInfoRecord, AchievementRecordReader, CountryRecord, ChangeRecord, MemCheckRequest, GameRecord, HelloResponse, AchievementRecord, AchievementGroupDefinition, TelemetryToken | the keys they read |

TxnPacket's methods are named after the DirtySDK TagField calls they wrap: Clear (0x0041FE20), SetNumber, SetString,
SetBinary, Find, Delete, GetString, GetNumber64, Reserve.

## What the exe says about the original objects

- The units were built with one set of flags, /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-, for 133 of the files the per-file
  variants were not needed. The files that still need other flags form groups: the EASTL users
  (/DEASTL_USER_DEFINED_ALLOCATOR, mostly /GS-: the achievement and user managers' containers), FeslDate/FeslDateTime
  (/GR: they are the only Fesl classes with RTTI) and the interface destructors that sit alone (/Ob2, see below).
- 0x004216B0..0x004238B0 holds each service's TXN command table followed by that service's reply readers (account:
  0x004216B0, then the country/error/name/persona/user readers; achievement: 0x00421E40, then its records; system:
  0x00422740, then HelloResponse and MemCheckRequest; game summary: 0x00422F20, then GameRecord; ranking: 0x004231C0,
  then the stats readers; theater: 0x004238B0). The services' methods and factories sit later (0x00426..0x0042E..).
  So a command table and its service's factory were in different objects: merged into one unit, the table's body
  comes first and VC8 gives the factory different registers (0x0042B8B0). AccountServiceCommands.cpp keeps 0x004216B0.
- An interface's deleting destructor (0x0041CB90, 0x0041CBB0, ...) is emitted with the first vftable that uses it;
  its implementation's own one folds into it (TitleInfoImpl's slot 20 is 0x0041CB90). Under /Ob1 these destructors
  only appear in a unit that emits the vftables, i.e. TitleParametersImpl's constructor (0x00429830), which builds
  every parameter implementation inline; until that constructor is written against the real member classes they stay
  in their own /Ob2 units.

## Method

- build/tmp scripts (not committed): a merger over tools/tu_restore.py's parser that moves an explicit set of
  functions into `<Class>.cpp` and reverts when daocheck loses a match; an identifier renamer that skips string
  literals and moves headers with `git mv`; a stand-in replacer that uses the manifest's learned bindings (each
  private struct's methods resolve to exe addresses) to replace a struct whose every method is a real class's method
  with that class, daochecked per file.
- Every step: daocheck on every touched file (no function lost), then build_objs + measure_link: identical stays
  24,870, equivalent 9, differs 1, unresolved 3, duplicates 0; lint --strict 0 hard.

## Left to do

- The fragment files still hold the TXN builders of the theater, ranking and game summary services, the connection
  state handlers, and the achievement and user managers' EASTL internals as free functions over private structs
  (`FeslObject`, `TagFieldOwner`, `FeslContext` ...). Each needs its function rewritten as the class's member against
  the real types; most use local register tricks (a fastcall view of a member call, volatile loads) that a member
  call has to reproduce, so they are function-by-function work with daocheck.
- `Debug` and `Allocator` are split like the other pairs. Allocator's interface vftable (0x00AE1770) is exactly the
  destructor and six pure slots; AllocatorImpl (0x00AE2DD4) adds Allocate and Free (slots 7, 8), which is what every
  FESL caller of the global 0x00C1D9E0 uses, so that global and Allocator::GetInstance are AllocatorImpl*.
- TitleParametersImpl holds its parameter objects by value; its constructor 0x00429830 is empty and its destructor
  0x00429940 is the implicit one (no own-vptr store, called by the deleting destructor 0x0042E1A0, which frees through
  the FESL allocator). The interfaces' destructors are inline and their deleting destructors are emitted there.
- SystemService's and GameSummaryService's request builders in their own units are members (Hello, Goodbye, Ping ...);
  the ones still in fragments (0x0042C4A0, 0x0042C580, 0x0042C620, 0x0042C910, 0x0042C9B0, 0x0042CA80, 0x0042CCB0)
  use the fastcall view of the attribute writer (0x00427C70) to reproduce ecx/edx and need rewriting as members.
- Moving a service's TXN command table into its own unit only works with the table's globals defined beside it;
  for the system and game summary services the table stays in the service unit.

## Counts (start of this work -> now)

- src/ThirdParty_Fesl: 221 files, 189 of them address-named fragments -> 220 files, 151 fragments (69 class units;
  the seven one-function interface-destructor units are folded into TitleParametersImpl.cpp).
- File-private struct definitions: 1,174 -> 1,092. FeslUnknown_<addr> headers: 154 -> 90.
- Placeholder names still in use: the remaining FeslUnknown_<addr> classes (records, the state handlers 0..18, the
  EASTL containers' element types) and FUN_/vfNN method names.

## Second pass (fesl2): builders, the connection states, class units

Claude Opus 5.5, branch claude/other-exe-fesl2.

- The request builders are service members. The game summary attribute writer 0x00427C70 is a thiscall member that
  does not read `this` (GameSummaryService::WriteAttributes); its callers keep the service in ecx because they are
  members too, so no fastcall view is needed. The ranking builders share `StatOwner`/`StatValue` with the game
  (FeslStatService.h) and their helpers (WriteKeys, WriteRankedKeys, WriteLeaderboard, WriteOwners,
  WriteOwnerQuery) are members; the stats writer 0x0042C2E0 is a free cdecl function. GetRankedStats and
  GetRankedStatsForOwners are overload pairs: VC8 lays an overload set out in reverse declaration order (checked
  with a two-slot test class), so each pair is declared slot 7 before slot 6. Slot names are the TXN names.
- The flag variants are mostly not needed: ConnectionManagerImpl's members from /GS-, /EHsc and
  /DEASTL_USER_DEFINED_ALLOCATOR fragments all match in one /GS unit. Where a unit is /GS- it is because a local
  holds a struct with a char array (VC8 /GS treats any struct containing a char array as a GS buffer unless the
  array sits in a union; checked with a test unit) and the exe has no cookie there.
- 0x00432E20 is slot 33 of the concrete manager 0x00435AA0 builds (DefaultConnectionManager::RegisterStates). It
  creates the nineteen states with `new` (StateHandler's operator new is 0x0041E210) and their inline
  constructors, which emits every state's scalar deleting destructor in that unit: the destructor-emitting
  stand-in functions are gone and the annotations sit there. A state's scalar deleting destructor passes its size
  to FESL::Free, which is why states of one size share one (0x004322C0 for 0x10 bytes, 0x00432DF0 for 0x14).
- The notifier at TransactorImpl+0x33C0 calls its listeners through ConnectionStateListener (one vftable,
  0x00AE1A8C, one slot shape): the separate listener interface was the same class.
- Reply handlers are stored in MemberCallback as two-word (multiple-inheritance) member pointers, the listener
  walks (ListenerList::FUN_00433210) take one-word ones. One unit cannot have both: the request senders go in
  ConnectionStateRequests.cpp under `#pragma pointers_to_members(full_generality, multiple_inheritance)`.
- An implicit annotation (a scalar deleting destructor, a vftable-emitted body) belongs with the code that makes
  the compiler emit it; moving that code without it loses the function (0x004224B0, 0x00433DE0 moved with theirs).
- Changing a slot's parameter types in an implementation class needs the interface's declaration changed too,
  or the slot becomes a new virtual and every later slot shifts (ConnectionManager vf19/vf20).
- ConnectionState16::OnActivate (0x00432D10) is NONMATCHING: only eax/edx swap (dev/nonmatching.tsv).
- The address library's 2026-12-02 19:15 commit (67f15f7, "523 functions from decomp-agent's list") gives several
  Fesl addresses names the code contradicts, so daocheck now reports name-only reference problems (0 bytes differ)
  in 40 Fesl functions that match byte for byte: 0x0041CE80 `Fesl::Alloc` and 0x0041CEC0 `Fesl::Free` are the
  EASTL allocator's allocate/deallocate (called with the allocator in ecx), 0x00421FB0 `FeslDateTime::FeslDateTime`
  is the achievement reader record's constructor, 0x004314F0 `FeslDate::FromString` is the 0x340-byte account
  record's assignment (it copies every field, the FeslDate at +0x148 among them). To go to the address-library agent.
- Counts (this pass, by build/tmp's counter: address-named `Fesl_block_*`/`Fesl_unit_*`/`FeslUnknown_*` files,
  include/Fesl/FeslUnknown_*.h, top-level struct/class/union definitions in src/ThirdParty_Fesl): fragments
  151 -> 140, FeslUnknown headers 90 -> 49, private structs 1,116 -> 1,041, functions in fragments 704 -> 499.
  Measuring link 24,658 -> 24,664 identical (16 equivalent, 1 differs, 3 unresolved); the duplicate count went 2 ->
  12 when the shared NxuStream2 library was rebuilt at 18:58 (NXU_hull.obj symbols), not from these changes.

### Left to do

- The rest of the state-handler reply code (0x00434480, 0x00434530, 0x004346A0, 0x00434950, 0x00435360, 0x00435620,
  0x00436380 ...) still sits in fragments: moved as text it compiles but differs, because it depends on the
  fragment's local declarations (stand-in types, forceinline copies); each needs rewriting against the real types.
- UserManagerImpl's 21 members stay in FeslUnknown_00442710.cpp (/GS-): 0x004438B0's UserInfoRecord local has no
  cookie in the exe, while the one member in UserManagerImpl.cpp matches only under /GS.
- The achievement and user managers' EASTL containers (0x00437..0x00443) are the bulk of what is left: template
  instantiations and their private element types.
