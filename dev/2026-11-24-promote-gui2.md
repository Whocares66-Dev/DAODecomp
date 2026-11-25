# promote-gui2 (2026-11-24)

Headers promoted from backlog-gui.txt (each a separate commit, compile alone; sizes asserted):
GUI/FloatyPool.h, GUI/GUIFloatyLayer.h, GUICharacterRecord, GUIJournal, GUIAchievementUnlocked, GUIChanters, GUIConversation,
GUICredits, GUIDeath, GUIGeneralScoreboard, GUIItemUpgrade, GUILightLoading, GUIMainMenu, GUIOptions, GUIPartyPicker,
GUISaveLoad, GUIScreenshotInfo, GUITactics, GUITooltips, GUIChampionshipScoreboard, GUITournamentScoreboard, GUILoading,
GUIMain, GUIStartMenu, GUICutscene, GUISkills, GUISpellsTalents, GUIWorldMap, GUICustomLoading (size unproven: no Clone),
Recipe, Ingredient, GeneralScoreboardEntry, ChampionshipScoreboardEntry, AppearanceSliderGroup (0x9C, new at 0x0073B7FF),
World/HitResult.h (size 0x30, 16-aligned; constructor 0x00648B10 matches on it).
Scene sizes read from the Clone allocation (push before the call): Championship/Tournament 0xDC, Loading 0xF4, Main 0xD0,
StartMenu 0xE8, Cutscene/Skills/SpellsTalents/WorldMap 0xC0.

## Naming issue for addr-lib-agent: GUI::GUIFloatyLayer is two classes
- 0x0063E400 constructor (0x50 bytes, Map + 3 arrays, no vtable; FloatyLayer::Get 0x00523880 news it; AddFloaty,
  RemoveFloaty, Update, CreateFloaty ... run on it) and
- the GUIScene-derived layer: 0x00724FE0 constructor ("FloatyLayer" movie), GetClassInfo/Clone/RegisterClass/OnShow, the
  scalar deleting destructors (0xC0 bytes, vftable 0x00B18210).
include/GUI/GUIFloatyLayer.h declares the first; the second needs another name (library side).

## Not promoted
- Nested in a HUB2 class (belong in its header): StageEntry (GameModePartyPicker::StageEntry, 0x34), GUIAchievementInfo and
  tagFilterData (GUICommunityFeatures), TattooEntry, CharData (GUIPaperdoll), SliderEntry (GUICharGen), Morph*ParamList.
- GUIMessage: include/GUI/GUIMessage.h already exists. GameModes, Messages: namespaces. AppearanceSlider<T>: template of
  GUICharGen. ItemTemplate: only a static ReadDisplay (no layout).
- FloatyPool<T> total size: 0x44 by the members; the library's statics are 0x48 apart (Mutex tail unproven).
- move_view.py could not move the private views of the template/odd-namespace ones (FloatyPool); GUICharacterRecord's
  views fail on their own stand-in GUIPaperdoll (hand-checked: UpdatePaperdoll MATCHes on the header).
