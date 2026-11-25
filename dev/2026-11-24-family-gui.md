# Family gui: class consolidation notes (2026-11-24)

## Done: GameMode (include/GameMode.h)
Real base SmartData::SmartObject, 30 virtual slots, sizeof 0x84 (checked by a typedef), members from tools/classview.py.
Slot names from the address library's GameMode::vftable row: 9 TakesData, 10 IsBaseMode, 11 IsFinished, 12 IsInterruptible,
16 ShouldShowSelectionRings, 17 ShouldUpdateLod, 18 RunsWorld, 19 RunsPerception, 20 UpdatesModule, 21 RunsAmbientDialog.
Phase 2: 229 files defined a private `class GameMode`; 105 now include the header (every MATCH kept, same function count,
scratch/conv.py, 6 jobs); 118 left, 6 not a class definition.

Causes of the 118 left (first compile error of the converted copy):
- 38 `SmartData::SmartObject` / `Messages::MessageReceiver` / `ECString` redefinition: the file carries stand-in copies of
  SmartObject, MessageReceiver, Observable, ECHashMap, Attribute, std::vector/wstring in a preamble. Stripping the preamble
  works only for 6; the derived GameMode* classes in the others declare `std::vector<std::wstring>` and Attribute members on
  the stand-ins, so they need their own real headers (GameModePregame, GameModeLoading, GameModeDialog ...) first.
- 17 ECHashMap/ECHashParams redefinition, 13 `Attribute` declared as non-class template, 6 std::vector/list with too many
  template arguments: stand-ins in the same preambles (other families' classes: CCreature, CAmbientDialogManager).
- 7 members the file reads by private names: `unk24` read as a field at +0x24 (CClientExoApp::GetLoadingData: inside the
  SmartObject base, not a GameMode member; needs the base layout), `vf2C` is IsFinished, `unk5C` is modeNumber,
  `Release(1)` is the deleting destructor (`delete p`). Rename in those files.

## Not started
IGUISystem (81 slots, table 0x00ADDDDC; CClientExoApp+0x158), GUISystem, DragonAgeGUISystem, GUIScene, GameModeController
and the GameMode* subclasses, ScaleformManager, GuiMovieSet, TokenManager, CameraRig, Floaty*. IGUISystem's base is
GameMode in some private copies and SmartObject in classview: unresolved; the exe's vftable/constructor 0x00401E20 decides.
No Phase 3 merges done. Tool: scratch/conv.py (not committed) moves files off a private class definition and keeps only
conversions that preserve the MATCH set.
