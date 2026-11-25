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

## Second round

| Class | Header | Evidence | Files moved |
|---|---|---|---|
| CNetLayer | include/CNetLayer.h (+ new CNetLayerWindow.h) | size 0x43250; windows[4] (0x950 each, __ehvec_ctor 0x00A3556A), players[4] (0x100), ListQueue at +0x43210 (0x00A355DD); the DAOH_* per-unit switches and unions are gone; `+0x42D54..0x43114` (0x3C0 bytes) is read by no instruction anywhere in .text (capstone scan of every [reg+disp] in the range) and stays padding; CNetLayerPlayerInfo.h no longer makes ~ECString inline in every includer | 30 |
| AIMaster | include/AIMaster.h (+ AIEventList.h, CSSubActionHandler.h) | 0xA0 bytes; nested AIMaster::LevelList (the old `namespace AIMaster` collided with the class); AIMaster::AIMaster 0x0064B2E0 and ::~AIMaster 0x0064AF50 MATCH on the real headers; AIEventList derives from Container12 (constructor 0x0067A850), its destructor is the inline PooledList one | 17 |
| CClientOptions | include/CClientOptions.h (+ DebugOptions.h) | 0x940 bytes (CreateGlobals 0x005EC7A0); 72 option Attributes + tail typed from the constructor 0x005E7DD0 (scripted: lea [esi+off] / callee address -> kind: int 0x403510, bool 0x478190, float, ECString); names from AddNamedMember (0x4564F0) for +0x280.. and the tail, `attr<offset>` before (the inline-registration names pair one slot off; not trusted); StaticClassInfo 0x005DD750 and GetClassInfo 0x005E52A0 MATCH on the DAO_DECLARE_CLASS_INFO idiom | 12 |
| SaveGame | include/SaveGame.h | 0x38 bytes, constructor 0x00642BA0 | 26 |
| Conversation | include/Conversation.h | 0xA0 bytes, constructor 0x007F1850; `resourceHandle` is an int (the exe clears it with Stub::ClearDword_0x0; Resources.h's `Resources` has no members) | 23 |
| SaveLoadProxy | (round 1) class-info idiom | StaticClassInfo 0x006CB690 and GetClassInfo 0x006D0420 MATCH | |

`tools/move_view.py` (with `--sub REGEX=>REPL` for a body rewrite common to a class, e.g. the private `Stub::GetFloat_0xC()` to `Get()`)
is the shared mover; limits: it needs the file to compile alone for the layout report (a file already broken by a
header change must be moved by hand), and it leaves a file whose private view has other stand-ins (SmartData::Attribute /
SmartObject / std::wstring / Stub; about 60% of the remaining ones).

Left, with cause: Journal (PlotDestinationMap.h and the Journal sources still remap `std`/`ECBase` by macro), DADM
(size unknown, 35 members, no constructor read), OnlineFeatures (three bases, 0x6F14+ bytes), ResMan, ContentManager,
CResGFF, AddInsManager, OfferManager: not started. The AIEventList method files (0x0064A580..0x0064A620) read
`PooledList* p` at +0 while the header gives the member as Container12's `data`; they need the Container12/PooledList
relationship settled before they move.
