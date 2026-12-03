#pragma once
#include "NoWinClassMacros.h"
// GameModeGUI: a GameMode (sizeof 0x9C). Drafted by tools/gen_headers.py from
// the matched files.
#include "SmartData/Attribute.h"
#include "GameMode.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class AreaTransitionMessage;
class ExitToStartMenuMessage;
class FindAbilityChainsMessage;
class GiftItemMessage;
class GameModeController;
class PerformAbilityMessage;
class ShowAllGuiLabelsMessage;
class ShowPartyPickerMessage;

class GameModeGUI : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();                                      // override slot 0, 0x00718700
    virtual SmartData::SmartObject *Clone();                                          // override slot 1, 0x00718DC0
    virtual void RegisterClass();                                                     // override slot 2, 0x00718EB0
    virtual void RegisterMessageHandlers();                                           // override slot 3, 0x00718E50
    virtual ~GameModeGUI();                                                           // override slot 4, 0x007185F0
    virtual void Enter();                                                             // override slot 6, 0x007187D0
    virtual void Leave(int arg);                                                      // override slot 7, 0x007188C0
    virtual void Update(float dt);                                                    // override slot 8, 0x00717FA0
    virtual bool IsFinished();                                                        // override slot 11, 0x00718730
    virtual bool IsInterruptible();                                                   // override slot 12, 0x00718740
    GameModeGUI(const GameModeGUI &other);                                            // 0x00718760
    GameModeGUI(GameModeController *controller, CameraRig *camera);                   // 0x00719080
    bool HandleMessage_AreaTransitionMessage(const ::AreaTransitionMessage &message); // 0x007180E0
    bool HandleMessage_FindAbilityChainsMessage(const ::FindAbilityChainsMessage &message); // 0x00718090
    bool HandleMessage_GiftItemMessage(const ::GiftItemMessage &message);                   // 0x00718210
    bool HandleMessage_PerformAbilityMessage(const ::PerformAbilityMessage &message);       // 0x00718110
    bool HandleMessage_ShowAllGuiLabelsMessage(const ::ShowAllGuiLabelsMessage &msg);       // 0x007182E0
    void RegisterHandler_AreaTransitionMessage();                                           // 0x00718A60
    void RegisterHandler_ExitToStartMenuMessage();                                          // 0x00718AF0
    void RegisterHandler_FindAbilityChainsMessage();                                        // 0x007189D0
    void RegisterHandler_GiftItemMessage();                                                 // 0x00718C10
    void RegisterHandler_PerformAbilityMessage();                                           // 0x00718B80
    void RegisterHandler_ShowAllGuiLabelsMessage();                                         // 0x00718CA0
    void RegisterHandler_ShowPartyPickerMessage();                                          // 0x00718D30
    void SetFinished();                                                                     // 0x00717BA0
    void SetScreen(int screenId);                                                           // 0x007183C0

    SmartData::Attribute<bool> closeSceneCompletely; // +0x84 structs.csv
    bool wasPaused;                                  // +0x94
    unsigned char popFullScreensOnLeave;             // +0x95
    char pad_0096[0x2];                              // +0x96 nothing proves a field here
    int screen;                                      // +0x98

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::AreaTransitionMessage &message);
    bool HandleMessage(const ::ExitToStartMenuMessage &message);
    bool HandleMessage(const ::FindAbilityChainsMessage &message);
    bool HandleMessage(const ::GiftItemMessage &message);
    bool HandleMessage(const ::PerformAbilityMessage &message);
    bool HandleMessage(const ::ShowAllGuiLabelsMessage &message);
    bool HandleMessage(const ::ShowPartyPickerMessage &message);
};
typedef char GameModeGUI_off_closeSceneCompletely[offsetof(GameModeGUI, closeSceneCompletely) == 0x84 ? 1 : -1];
typedef char GameModeGUI_off_wasPaused[offsetof(GameModeGUI, wasPaused) == 0x94 ? 1 : -1];
typedef char GameModeGUI_off_popFullScreensOnLeave[offsetof(GameModeGUI, popFullScreensOnLeave) == 0x95 ? 1 : -1];
typedef char GameModeGUI_off_screen[offsetof(GameModeGUI, screen) == 0x98 ? 1 : -1];
typedef char GameModeGUI_size_check[sizeof(GameModeGUI) == 0x9C ? 1 : -1];
