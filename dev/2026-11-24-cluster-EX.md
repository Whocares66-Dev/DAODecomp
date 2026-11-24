# Cluster EX: Resources.h's CClientExoApp, ECString::operator<, ResourceSource.cpp (2026-11-24)

## Done

- **Resources.h** no longer defines a private `CClientExoApp`: it forward-declares the class (it only declares
  `g_clientExoApp`), and the units that call its members include the real `CClientExoApp.h`:
  - `Resources.cpp` (22/22, GetGameMode from the real class);
  - `CutscenePlayer::SetStageByTag` 0x007D2AA0: its `#define GetGameMode() ...` injection and private non-template
    `SmartData::Attribute` are gone; the party's leader is the real `SmartData::Attribute<unsigned int>`. MATCH.
  - `Conversation::~Conversation` 0x007F0F50: its `#define GetGameMode() ...` injection and fake `std::vector` are gone;
    `usedLines`/`participants` are the real `ECBase::ECDynArray`, the walk is `participants.size()` /
    `participants.GetOrDefault(i)`. Bytes identical; it fails only on the name of 0x00C11C34 (below).
- **ECString::operator<** 0x00414600 is declared in ECString.h (one small block, beside `operator>`): thiscall,
  `compare(0, size(), other) < 0`, ret 4. Its only caller in the exe is `ResourceSource::ComesBefore` 0x004E6660 (call
  at 0x004E66B4; scanned every `call rel32` in .text), so the original ECString had the member and nothing else compared
  ECStrings with `<` out of line. It is **not const** (like ECString's operator==): declared const, std::less<ECString>
  picks it and InputModes' `std::map<ECString, InputModeGroup>` find 0x0088ECA0 (59) and operator[] 0x008909D0 (168)
  stop matching, because the exe inlines std's own compare there. Non-const, both match and ComesBefore still calls
  the member. Measured over ECString.h's whole reach (below).
- **ResourceSource.cpp** is on the real headers (`ECResMan/ResourceSource.h`, `Resource.h`, `ECBase/ECHashMap.h`): its
  private ECString, Resource, ECHashMap, NameList, ResourceMap and ResourceSource are gone. 12/12 MATCH (master 12/12
  on its private world). Two header facts it needed, each measured:
  - **`Resource::CanClose()`** (inline, no out-of-line copy, name INFERRED): `ResourceSource::Close` 0x004E6740 matches
    only with the test as the resource's own inline member call; the same condition written in the caller scores 136.
  - **`ECHashMap::erase(Cursor*)`'s body** (0x004D0B30) is now in ECHashMap.h, out of class (one out-of-line copy per
    instantiation). With only the declaration, Close scores 14: a visible callee body again (pattern RI).
  - `ComesBefore` is `name < o->name` on the real operator.
- **ResourceSource.h's +0x50**: already `std::vector<ECString, StringAllocator<ECString> >`, which addr-lib's reading
  of ~ResourceSource (vector destructor 0x004072E0 on +0x50) agrees with; only `NameList` (a separate class, 0x004DFA60)
  holds a `std::list`. No change needed.

## Not done

- **The three CProjectileManager.h files** (0x006C1400 SetAppearance, 0x00661C70 FireProjectile, 0x006D96B0
  FIREPROJECTILE) inject into **CProjectileManager.h's** private CClientExoApp, not Resources.h's. Forward-declaring that
  one and including the real header fails: CProjectileManager.h carries a whole private world (fake list/vector,
  FixedArray, ECList, a one-parameter `SmartData::Attribute<T>`, CProjectile with placeholder slots) that clashes with
  the real SmartData the real CClientExoApp pulls in. That header is a cluster of its own (11 units reach it).
- `Messages/Private/MemberFunctionMessageHandler.h` carries another private CClientExoApp (not touched).

## Names for addr-lib

- **0x00C11C34**, named `Conversation::VectorAtOrEmpty<Conversation::Participant>::s_empty`, is
  `ECBase::ECDynArray<Conversation::Participant>::s_default`: `~Conversation` 0x007F0F50 reads it at +0x100 as the
  out-of-range element of the participants array (`GetOrDefault`), and compiles to the exe's bytes on the real
  ECDynArray failing only on this name.
