# 2026-11-23: findings from the reset, the header work and the first link

Kept so they are not lost. Numbers are for master as of this note (after the reset to before the concatenation).

## Where master stands

- Master was reset to 475a024ed (the commit before the concatenation bef9175cd) plus the independent tools and AGENTS.md
  commits. The concatenated work is on the branch `concatenated`; the VM's integration branch on `vm-integration`.
- Full check of master (tools/daocheck.py on every src/ file): 22,917 functions, 22,520 MATCH (98.3%). Of the rest:
  385 have identical bytes but a call names another function than the exe has there (mostly the two string types,
  below), 7 are in units that don't compile, 5 differ in bytes.
- 19 verified class files from `concatenated` were brought in as units (one commit each, only headers new to master),
  70 functions, all MATCH, 13 of them new to master.

## Library code

- Only DAOAddressLibrary data/libmatch.csv rows with how=bytes prove a function is a library's own code. how=called is a
  name from a call site, never compared (137 files removed on such rows were restored, 55aac2c4d).
- The removable list (byte-proven, symbol settled) is DAOAddressLibrary build/for-decomp/libmatch-removable.tsv.
- LTCG-changed library code cannot match the rebuilt libraries; it stays decompiled until a /GL rebuild matches it.

## Two string types, told apart by bytes

The game uses both std::wstring (std::allocator) and basic_string<wchar_t, char_traits<wchar_t>,
ECMemory::StringAllocator<wchar_t>> (ECBase::ECString derives from it). Compiled with VC8 and compared:
0x00405EB0 is the StringAllocator string's _Copy (136 bytes), 0x004057D0 is std::wstring's _Copy (128 bytes); each fails
at the other's address. 0x004C0C40 (named StringAllocator _Copy upstream) is neither (132 bytes): sent to addr-lib-agent.
Which type a call site uses is decided by the address it calls, never by a name.

## The build recipe and the link

- Recipe (fnv_decomp's build/units.json scheme): 18,291 units, 22,885 functions with their decorated symbols; 7 units
  don't compile, 10 functions are ambiguous overloads. Compiling all of master takes about 4 minutes (16 jobs).
- Census of the objects: 28,075 referenced symbols no object defines; 69 strong duplicates; 1,697 inline/template
  functions compiled to different sizes in different objects (the stand-in classes, ranked by class in
  build/link/class-conflicts.json: std stand-ins, ECDynArray in seven made-up namespaces, IAttribute and
  ObserverNotification vftables of different sizes, ...).
- Bindings: the checker's learned symbols from matched code give 49,684 symbol -> address bindings; 6,109 symbols mean
  different addresses in different objects, so bindings must be per object. Per object, 80.7% of 142,013 external
  references are proven by that object's matched code, 5.8% bound by name, 13.6% unbound (mostly C++ functions referenced
  by inline helper code, plus CRT helpers and imports the libraries supply).
- First measuring link (VC8 link.exe, all objects, the game's CRT from KB971090, the matching third-party builds, Windows
  import libraries; /FORCE:MULTIPLE only to measure): runs end to end. 27,549 unresolved externals, 1,605 duplicate
  definitions. Missing from the toolchain: dinput8.lib, dxguid.lib (DirectX SDK), lgLcd.lib (Logitech). One object
  (0x0068C1E0 CCArea copy constructor) aborts the linker with LNK1179 (two COMDATs of one unnamed-struct copy constructor).
- Next: rename every object's references and definitions to canonical per-address symbols from the bindings (COFF symbol
  table rewrite), fill the gaps from the exe, place functions at their original addresses, compare bytes.

## Headers

- "Proven" from the exe comparison means the exe contradicts nothing in the header's layout. It is not completeness, and
  a header is only proven if every header it depends on is (bottom-up).
- At 418483f4e: 1,098 proven, 148 contradicted, 225 unjudged, 43 helpers (no classes). 187 proven headers include a
  non-proven one (25 contradicted, 54 unjudged).
- tools/header_fix.py fixed 24 of the 148 (277 -> 245 contradictions). Its refusals: 66 missing RTTI base subobjects,
  16 _purecall slots, ~60 members at the wrong offset. It is being extended to fix those three mechanically.

## Rules learned today (also in memory)

- Do the work in batch: apply all, check once, agents once.
- Never a change with unbounded blast radius: know a change's affected units before making it.
- Check the kind of evidence behind a record, not just that it exists.
