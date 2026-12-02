#pragma once
#include "NoWinClassMacros.h"
// IGUISystem: interface of the GUI system. RTTI base SmartData::SmartObject at
// +0 (vftable 0x00ADDDDC with tables at +8/+0x1C/+0x20, 81 slots, destructor
// 0x00401E20 stores the four and jumps to ~SmartObject); no members of its own:
// NullGUISystem is 0x58 bytes. Implemented by GUI::GUISystem/DragonAgeGUISystem
// and NullGUISystem. Slot names come from the implementations' address-library
// names; signatures not read stay void*.
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
// The engine names these members; <windows.h>, when a unit includes it first,
// maps them to its A/W functions, which would make them two new slots here
// (SetCursor at +0x118 instead of +0x110, ClearCursorLookTarget 0x0070BF00).
#undef GetClassInfo
#undef RegisterClass
namespace GUI
{
class GUIScene;
}
class IGUISystem : public SmartData::SmartObject
{
  public:
    virtual Messages::ClassInfo *GetClassInfo(); // slot 0
    virtual SmartData::SmartObject *Clone();     // slot 1
    virtual int RegisterClass();                 // slot 2
    virtual void RegisterMessageHandlers() {}      // slot 3
    virtual ~IGUISystem()
    {
    } // slot 4, 0x00401E20 (inline: GUISystem's destructor
      // 0x00524880 has its body in place)
    virtual bool Initialize(void *arg) { return false; }   // slot 5
    virtual bool vf18() // slot 6 (InitializeGUISounds 0x005D44F0 returns it): Stub::ReturnFalse 0x005C5E80
    {
        return false;
    }
    virtual bool Shutdown() { return false; }              // slot 7
    virtual void Update(float a, float b,
                        bool paused) {}                          // slot 8 (GUISystem 0x00523B80 passes it unchanged to
                                                             // ScaleformManager::Update/DeliverAllTokens, bool)
    virtual void CacheInGameScenes() {}                          // slot 9
    virtual void Unload() {}                                     // slot 10
    virtual void SetGuiVisible(bool visible) {}                  // slot 11
    virtual int SceneIdByName(const ECBase::ECString &name); // slot 12
    // slot 13: DragonAgeGUISystem's 0x0060AEB0 reads one argument (cmp
    // [esp+4],-1), returns al, ret 4; GUISystem's is Stub::ReturnFalse_4
    // 0x0091FC50 (xor al,al; ret 4); ShowHud 0x00606CA0 pushes the scene id
    virtual bool ShowScene(int sceneId) { return false; }
    virtual bool CloseScene(int sceneId) { return false; }                    // slot 14
    virtual bool HideScene(int sceneId) { return false; }                     // slot 15
    virtual void PopAllFullScreens() {}                        // slot 16
    virtual void OpenScreen(const ECBase::ECString &name) {}   // slot 17 (GUISystem 0x00523BF0: the argument goes unchanged
                                                           // to SceneIdByName (slot 12, const ECString&))
    virtual void CloseScreen(const ECBase::ECString &name) {}   // slot 18 (GUISystem 0x00523FF0: the argument goes
                                                            // unchanged to SceneIdByName (slot 12, const ECString&))
    virtual void HideScreen(const ECBase::ECString &name) {}    // slot 19
    virtual void CacheScene(unsigned int id) {}                 // slot 20
    virtual void UncacheScene(unsigned int id) {}               // slot 21
    virtual void InvokeOnScene(int sceneId, ECBase::ECString *function,
                               ECBase::ECString *argument) {}               // slot 22
    virtual void DisplayStatusMessage(void *text, unsigned int colour) {}   // slot 23
    virtual GUI::GUIScene *Scene(int key) { return 0; }                                // slot 24
    virtual void SetShowBookBack(bool show) {}                              // slot 25
    virtual bool GetShowBookBack() { return false; }                                       // slot 26
    virtual void ShowHud() {}                                               // slot 27
    virtual void CloseHud() {}                                              // slot 28
    virtual void HideHud() {}                                               // slot 29
    virtual void ShowStartMenu() {}                                         // slot 30
    virtual void CloseStartMenu() {}                                        // slot 31
    virtual void ShowLoading() {}                                           // slot 32
    virtual void CloseLoading() {}                                          // slot 33
    virtual void ShowConversation() {}                                      // slot 34
    virtual void CloseConversation() {}                                     // slot 35
    virtual void ShowSlideshow() {}                                         // slot 36
    virtual void CloseSlideshow() {}                                        // slot 37
    virtual void ShowCutscene() {}                                          // slot 38
    virtual void CloseCutscene() {}                                         // slot 39
    virtual void ShowContextMenu() {}                                       // slot 40
    virtual void CloseContextMenu() {}                                      // slot 41
    virtual void ShowSceneId2() {}                                          // slot 42
    virtual void CloseSceneId2() {}                                         // slot 43
    virtual void ShowInventory() {}                                         // slot 44
    virtual void CloseInventory() {}                                        // slot 45
    virtual void ShowJournal() {}                                           // slot 46
    virtual void CloseJournal() {}                                          // slot 47
    virtual void ShowSpellsTalents() {}                                     // slot 48
    virtual void CloseSpellsTalents() {}                                    // slot 49
    virtual void ShowSkills() {}                                            // slot 50
    virtual void CloseSkills() {}                                           // slot 51
    virtual void ShowOptions() {}                                           // slot 52
    virtual void CloseOptions() {}                                          // slot 53
    virtual void ShowMap() {}                                               // slot 54
    virtual void CloseMap() {}                                              // slot 55
    virtual void ShowWorldMap() {}                                          // slot 56
    virtual void CloseWorldMap() {}                                         // slot 57
    virtual void ShowCharacterRecord() {}                                   // slot 58
    virtual void CloseCharacterRecord() {}                                  // slot 59
    virtual void ShowCharGen() {}                                           // slot 60
    virtual void CloseCharGen() {}                                          // slot 61
    virtual void ShowChanters() {}                                          // slot 62
    virtual void CloseChanters() {}                                         // slot 63
    virtual void ShowDeathScreen() {}                                       // slot 64
#pragma warning(push)
#pragma warning(disable : 4716) // the exe's slots 65..67 are the shared empty stub: no value is set
    virtual bool CloseDeathScreen() {}                                      // slot 65
    virtual bool ShowTactics() {}                                           // slot 66
    virtual bool CloseTactics() {}
#pragma warning(pop)                                          // slot 67
    virtual void SetCursor(ECBase::ECString *name) {}                       // slot 68
    virtual void SetDefaultCursorName(const ECBase::ECString &name) {}      // slot 69
    virtual bool ShowAchievementUnlocked(void *a, void *b, void *icon,
                                         float d) { return false; }   // slot 70
    virtual bool MouseOverInterface() { return false; }               // slot 71
    virtual int GetSelectionBox() { return 0; }                   // slot 72
    // slot 73: the column is passed on as the ECString it is (GUISystem
    // 0x00523A60); callers convert a literal at the call
    // (GameModeExplore::HandleMessage_MoveCharacterToLocationMessage 0x0070C9A0:
    // no /GS buffer check)
    virtual void PlayGUISound(int row, const ECBase::ECString &column) {}
    virtual void PlaySound(void *eventName) {}             // slot 74
    virtual void vf12C() {}                                // slot 75
    virtual void vf130() {}                                // slot 76
    virtual void OnGameModeChanged() {}                    // slot 77
    virtual void PrintMovieHierarchy(void *movieName) {}   // slot 78
    virtual bool IsMovieOnStage(const void *movieName,
                                const void *name) { return false; }                    // slot 79
    virtual void CallFunctionOnMovie(void *name, void *a, void *b) {}   // slot 80
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassIdPtr() throw(); // 0x00401DB0 (the class's StaticClassInfo)
};
