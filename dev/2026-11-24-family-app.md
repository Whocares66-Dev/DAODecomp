# Family `app`: class consolidation notes (2026-11-24)

## Real headers

| Class | Header | Evidence | Files moved (of private copies in the family) |
|---|---|---|---|
| CClientExoApp | include/CClientExoApp.h (+ Math/SineFade.h) | size 0x2F0 (CreateInstance 0x005DCC20), constructor 0x005DC510 stores/constructs every member; real SmartObject (0x58), real Attribute<bool/ECString/ECDynArray<ModuleInfo*>, IndexedPointerMemberLookup>, ECString, ECDynArray, CKeyboardLCD, ECDynArray<ECString>; all offsets checked by compiler (offsetof typedefs, sizeof == 0x2F0); no padding arrays (the 0x164/0x16C words and 0x2EC are `int unkXXX`) | 62 of 182 |
| EclipseGame | include/EclipseGame.h | size 0x280 (Create 0x0040DF70), constructor 0x0040DCB0; ListQueue<void*> at +0x3C/+0x260, VectorUA4f(true) at +0x54, Mutex at +0x90, ECString members, ECDynArray<unsigned> at +0x1F8; offsets/size checked by compiler; Resources.h no longer includes it (the 8 users that need it include it) | 40 of 103 |
| SaveLoadProxy | include/SaveLoadProxy.h | size 0x184 (Initialize 0x005DBF08), constructor 0x006D2230, registered names (OpenSlot, SavingEnabled, Mode, CurrentHero, CurrentHeroDir, SaveName, SaveFileList, HeroList, ImportItemIssues); layout checked by compiler | 12 of 51 |

The move script (scratch, not committed) compiles each file with `/d1reportSingleClassLayout<Class>` to get the private
view's field offsets, renames each private field to the real member at the same offset, replaces the private class block
and `extern` by the include, and keeps the file only if every function that matched still matches. Measured over the
reach of each changed header (CClientExoApp.h, EclipseGame.h, Resources.h includers, SaveLoadProxy.h) against
d1db5dca2: no function lost (324 matched functions before and after in the CClientExoApp/EclipseGame/Resources reach).

## Why the remaining files stay on private copies

- Other stand-ins in the same file clash with real headers: `std::wstring` (16+ files; converting to ECString loses the
  MATCH by name: the library names the ECString members `std::wstring::...`), SmartData::Attribute/NoMemberLookup,
  ECDynArray, std::vector/std::list, Stub, LocString, SmartObject (about 45 compile errors by that cause).
- GUI system: `guiSystem` is IGUISystem* / GUI::DragonAgeGUISystem* (SetGUISystem 0x005D4F20); 214 files carry their own
  DragonAgeGUISystem and 94 an IGUISystem; about 25 app files fail to convert/use it until the GUI family has a header.
- Getters (GetItemById, GetCreatureById ... 0x005D5840..0x005D5C60): their files return int/void* through private
  CGameObjectArray/GameObject stand-ins; they need real CGameObject/CGameObjectArray headers first.
- CClientExoApp::CClientExoApp 0x005DC510 (real headers compile; differs from +0x65 on): the exe builds the
  `ECDynArray<ModuleInfo*>(0)` temporary with an unwind state (`mov byte ptr [esp+0x64],1` before the Attribute
  constructor) and destroys it through `std::vector<void*>::_Tidy`; the real ECDynArray gives a different state count.
  Needs `ECDynArray`'s constructor/destructor shapes settled (not the class). The file stays on its stand-ins.
- CClientExoApp::StaticClassInfo/RegisterClass: the class-info statics (`SmartObject::s_classInfo`,
  `SmartObject::GetClassInfo::s_guard`) cannot be declared in the real SmartObject (the nested name `GetClassInfo`
  collides with the virtual of the same name).

## Classes not done

- CClientOptions (57 private copies): ~0x940 bytes, 90 Attribute members whose names/kinds come from an 18 KB
  constructor (0x005E7DD0); header not started.
- AIMaster (31): `include/AIMaster/LevelList.h` declares `namespace AIMaster`, which collides with `class AIMaster`;
  the exe's class is `AIMaster::LevelList` nested (0x14-byte elements, __ehvec_ctor x5 at +0), plus Container12 at +0x64
  (a 4-byte object), EffectsManager*, CSCommandHandler*, CSSubActionHandler*, ECString at +0x78; size 0xA0.
- CNetLayer (42): header has padding past +0x104; not done.
- OnlineFeatures (137), Conversation (76), Journal (56), DADM (55), SaveGame (53), ResMan (49), ContentManager (47),
  CResGFF (45), AddInsManager (43), OfferManager (42), Console, ECLog, Plots, Notifications, ...: not started.
- Phase 3 (`consolidate_class.py EclipseGame`): "class has outstanding work or no matched functions"; not run for others.

## Helper scripts (scratch/, uncommitted)

`run.py` (daocheck --json, 6 jobs, per-file match sets), `lay.py` (class layout report), `move_cls.py` (private-view
to real-header mover), `accept_moved.py` (keeps a moved file only if nothing that matched stops matching), `cmp.py`.
