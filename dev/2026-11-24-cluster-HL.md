# Cluster HL: loader layer, one definition per class

- include/GFxLoaderLayer.h and every DAO_GFX_LAYER_* / include-guard trick are gone. The 25 loader-layer root headers are
  plain `#pragma once` headers; GFxLoader.h is the aggregate (GFxSharedState.h pulls GFxLog.h, GFxZlibSupport.h and
  GFxJpegSupport.h at its end for the typed setters, GFxLog.h pulls GFxSharedState.h).
- gfx/GFxLoader.h and gfx/GFxLog.h are one-line includes of the root headers (fewer includer edits than splitting).
  Their older duplicate definitions (GFxState ... GFxLoader, GFxLog) are deleted.
- GFxFileOpener.h no longer includes GFile.h / GSysFile.h (it only needs `class GFile;`): root GFile.h and
  gfx/GFile.h are two definitions of one class (agent HS2's list) and must not meet in one unit. GFxFileOpener.cpp includes them.
- GFxStyles_unit.cpp: GFxImageCreator::CreateImage takes the game's GUI::ImageCreateInfo; the unit's call passes the
  gfx GFxImageCreateInfo through a cast (as GFxMovieImageLoadTask does). Bytes unchanged.
- GASValueProperty.h: its include of the layer header became GFxLoader.h.
- include/GFxSharedStateImpl.h (no includers; a private copy of GFxSharedState, GFileConstants, GLock) deleted.
- Measured: union reach of all changed headers (97 units) vs master: 478 functions, 476 match both before and after, nothing worse.

## Second pass (coordinator's list): measured, nothing changed

1. SynchSafePointerList.h legacy branches: only ~Morph 0x0056EC40 still defines DAO_SSPL_LEGACY. Dropping the define
   fails to compile (the unit carries its own std::wstring/pair/_Container_base/list stand-ins, which collide with the
   real ones the real list base pulls in); the real-header ~Morph is recorded in dev/2026-11-24-cluster-SL.md as
   score 246-257 (frame 0x18 against 0x14). A private copy of the legacy view inside the unit would be a stand-in, so
   ~Morph stays OPEN on the switch and the legacy branches stay.
2. CGameObject.h on the real SmartData/Attribute.h (replacing the 4-argument legacy declaration): over its full reach
   (283 units) 299 of 324 functions matched before, 259 of 321 after; 35 units fail to compile or lose matches
   (Messages/Observable.h C4430, ECHashMap::Find, std::pair, vector C2588, MovementPath.h ...): they are written
   against the legacy shape and fake std and need their own rewrites. Reverted; the units must migrate first.
3. MemberFunctionMessageHandler.h CCArea/CCCreature/CCItem: the real classes name their handlers
   HandleMessage_<Message>, the stub classes in the header name them HandleMessage (the RTTI of the member-pointer
   template arguments), and the ten CC*::RegisterHandler_* units define their own CCItem/CCCreature receivers
   (one through `#define CCItem`). Replacing the stubs means rewriting those units; not attempted.

## Third pass

- MemberFunctionMessageHandler.h: the stub CCArea / CCCreature / CCItem classes are gone (forward declarations only).
  The real CCArea.h, CCCreature.h and CCItem.h declare the exe's overloaded `HandleMessage(const <Message>&)` (the name
  the handler RTTI carries: ...?HandleMessage@1@QAE_NABV2@@Z) beside their HandleMessage_<Message> functions. The twelve
  CC*::RegisterHandler_* units (and CCArea's OnMinimapScaleChanged) include the real headers and derive Registration::<Class>
  from them; no #define CCItem / CCCreatureCallbacks, no stub CCObject/ItemPossessor. The catalog unit
  src/Messaging/MemberFunctionMessageHandler.cpp drops its 17 CCArea/CCCreature/CCItem instantiations (each RegisterHandler
  unit instantiates its own). Reach 300 units: 315 of 315 functions match before and after.
- CGameObject.h on the real SmartData/Attribute.h: three Script command units moved onto the real wstring / ECString
  (SETTAG, SETOBJECTTAG, HANDLEEVENT_STRING; still MATCH on both headers). The remaining ~57 units of the 60 that break
  (first compile error per unit: private std::wstring / vector / hash_map / ECHashMap / Stub / Core / Attribute-policy
  stand-ins in the unit or in headers such as AIMaster/LevelList.h and MovementPath.h) are not migrated: GETRESREF x2
  (0x006594E0, 0x006D73F0) keep a pack(1) frame hack that needs a 24-byte string and score 29 on the real ECString (frame
  0x8c against 0x94); LoadFromSaveStruct 0x007C2BE0 on the real CCSoundObject/BlockRef scores 701 (the exe passes the
  address of a zeroed local as the default). CGameObject.h stays on its legacy declaration until those units move.
