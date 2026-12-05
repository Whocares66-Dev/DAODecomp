#pragma once
#include "NoWinClassMacros.h"
// GameModeController (sizeof 0xD8): owns the game modes and switches between
// them. Drafted by tools/gen_headers.py from the matched files, offsets and
// size checked below. sizeof 0xD8 (structs.csv / matched files), 0 virtual
// slots own, 5 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "Messages/ClassInfo.h"
#include "Math/SineFade.h"
#include "GameModeRequest.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
class CameraControllerExplore;
class CameraRig;
class GameMode;
class GameModeData;
class GameModeRequest;
namespace Gff4
{
class StructReader;
}
namespace GUI
{
class GUIMessage;
}
namespace Messages
{
class GameMessage;
}
class LoadGameMessage;
class OpenConsoleMessage;
class PauseMessage;
class RawInputMessage;
class SaveGameMessage;
class SelectNextCharacterMessage;
class SelectPreviousCharacterMessage;
class SetGameModeMessage;
class ShutDownToStartMenuMessage;
class TakeScreenshotMessage;
class UnpauseMessage;
class UserTogglePauseMessage;
namespace Messages
{
class ClassInfo;
}

class GameModeController : public SmartData::SmartObject
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()         // StaticClassInfo 0x0063FF40
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00640C20
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00641780
    virtual void RegisterClass();                // override slot 2, 0x00642B80
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00642AD0
    virtual ~GameModeController();               // override slot 4, 0x00640E40
    // virtual ~GameModeController();  // override slot 2 of the table at +8,
    // 0x00640C50 (not declared: secondary table) virtual ~GameModeController();
    // // override slot 1 of the table at +28, 0x00640C30 (not declared: secondary
    // table) virtual ~GameModeController();  // override slot 0 of the table at
    // +32, 0x00640C40 (not declared: secondary table)
    void ClearRequests();                                                   // 0x00641700
    void DestroyModes();                                                    // 0x0063FFA0
    GameModeController(const GameModeController &other);                    // 0x00641050
    GameModeController();                                                   // 0x00641370
    int GetGameMode();                                                      // 0x00640060
    bool HandleMessage_GUIMessage(const ::GUI::GUIMessage &message);        // 0x006400E0
    bool HandleMessage_GameMessage(const ::Messages::GameMessage &message); // 0x00640080
    bool HandleMessage_LoadGameMessage(const ::LoadGameMessage &message);   // 0x00640140
    bool HandleMessage_OpenConsoleMessage(void *msg);               // body uses the raw parameter  // 0x006401A0
    bool HandleMessage_PauseMessage(const ::PauseMessage &message); // 0x00640100
    void HandleMessage_RawInputMessage(void *msg);                  // body uses the raw parameter  // 0x0063FE70
    bool HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage &message); // 0x00640160
    bool HandleMessage_SetGameModeMessage(const ::SetGameModeMessage &message);                 // 0x006416E0
    bool HandleMessage_UnpauseMessage(const ::UnpauseMessage &message);                         // 0x00640120
    bool HandleMessage_UserTogglePauseMessage(void *msg); // body uses the raw parameter  // 0x006403C0
    bool HandleMessage_TakeScreenshotMessage(const ::TakeScreenshotMessage &message); // 0x00642050
    bool HasLoadingRequest();                                                         // 0x00640360
    int Initialize(int startMode);                                                    // 0x00641870
    void InsertRequest(const Gff4::StructReader &value,
                       unsigned index);                    // 0x00641220
    bool IsLoading();                                      // 0x00640070
    void OnPausedChanged(bool paused);                     // 0x006402F0
    void RegisterHandler_GUIMessage();                     // 0x006405D0
    void RegisterHandler_GameMessage();                    // 0x006404F0
    void RegisterHandler_LoadGameMessage();                // 0x006408B0
    void RegisterHandler_OpenConsoleMessage();             // 0x00640630
    void RegisterHandler_PauseMessage();                   // 0x006406B0
    void RegisterHandler_RawInputMessage();                // 0x00640A30
    void RegisterHandler_SaveGameMessage();                // 0x00640830
    void RegisterHandler_SelectNextCharacterMessage();     // 0x00640930
    void RegisterHandler_SelectPreviousCharacterMessage(); // 0x006409B0
    void RegisterHandler_SetGameModeMessage();             // 0x006417F0
    void RegisterHandler_ShutDownToStartMenuMessage();     // 0x00640550
    void RegisterHandler_TakeScreenshotMessage();          // 0x00642A50
    void RegisterHandler_UnpauseMessage();                 // 0x00640730
    void RegisterHandler_UserTogglePauseMessage();         // 0x006407B0
    static ECBase::ECString s_screenshotPrefix;
    // All direct callers pass their game mode in ECX. The body uses the global controller.
    static void __fastcall RequestCameraReset(GameMode *mode); // 0x006949C0
    void SetGameMode(int mode, int force, GameModeData *data); // 0x006414A0
    void SetRoofFade(bool on, float length, bool flag);        // 0x00640250
    void ShowRoofsForScene(bool restore);                      // 0x006403F0
    void Shutdown();                                           // 0x00642010
    void SwitchMode();                                         // 0x00641D30
    bool TakeRequest(GameModeRequest *out, bool *taken,
                     bool *fromQueue); // 0x00640C60
    void Update(float dt);             // 0x00641F90
    void PreUpdate();                  // 0x005BDCF0 (folded no-op)

    GameMode **modes;                                 // +0x58
    CameraRig *cameraRig;                             // +0x5C
    CameraControllerExplore *cameraController;        // +0x60
    SmartData::Attribute<int> currentModeAttribute;   // +0x64 structs.csv
    GameMode *currentModeObject;                      // +0x74
    int currentMode;                                  // +0x78 structs.csv
    int requestedFromMode;                            // +0x7C structs.csv
    int requestForce;                                 // +0x80 structs.csv
    int clearedAtSwitch;                              // +0x84
    int previousMode;                                 // +0x88 structs.csv
    GameModeRequest baseRequest;                      // +0x8C
    ECBase::ECDynArray<GameModeRequest> requestQueue; // +0x9C
    void *field_0xAC;                                 // +0xAC: one byte the constructor allocates and the
                                                      // destructor frees
    Math::SineFade roofFade;                          // +0xB0
    float roofFadeValueCopy;                          // +0xD0
    bool roofFadeFlag;                                // +0xD4 structs.csv; a bool: CCArea::Update 0x0068AF30
                                                      // passes it to SetCutoff without conversion
    char pad_00D5[0x3];                               // +0xD5 to the end, nothing proves a field

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::GUI::GUIMessage &message);
    bool HandleMessage(const ::Messages::GameMessage &message);
    bool HandleMessage(const ::LoadGameMessage &message);
    bool HandleMessage(const ::OpenConsoleMessage &message);
    bool HandleMessage(const ::PauseMessage &message);
    bool HandleMessage(const ::RawInputMessage &message);
    bool HandleMessage(const ::SaveGameMessage &message);
    bool HandleMessage(const ::SelectNextCharacterMessage &message);
    bool HandleMessage(const ::SelectPreviousCharacterMessage &message);
    bool HandleMessage(const ::SetGameModeMessage &message);
    bool HandleMessage(const ::ShutDownToStartMenuMessage &message);
    bool HandleMessage(const ::TakeScreenshotMessage &message);
    bool HandleMessage(const ::UnpauseMessage &message);
    bool HandleMessage(const ::UserTogglePauseMessage &message);
};
typedef char GameModeController_off_modes[offsetof(GameModeController, modes) == 0x58 ? 1 : -1];
typedef char GameModeController_off_cameraRig[offsetof(GameModeController, cameraRig) == 0x5C ? 1 : -1];
typedef char GameModeController_off_cameraController[offsetof(GameModeController, cameraController) == 0x60 ? 1 : -1];
typedef char
    GameModeController_off_currentModeAttribute[offsetof(GameModeController, currentModeAttribute) == 0x64 ? 1 : -1];
typedef char GameModeController_off_currentModeObject[offsetof(GameModeController, currentModeObject) == 0x74 ? 1 : -1];
typedef char GameModeController_off_currentMode[offsetof(GameModeController, currentMode) == 0x78 ? 1 : -1];
typedef char GameModeController_off_requestedFromMode[offsetof(GameModeController, requestedFromMode) == 0x7C ? 1 : -1];
typedef char GameModeController_off_requestForce[offsetof(GameModeController, requestForce) == 0x80 ? 1 : -1];
typedef char GameModeController_off_clearedAtSwitch[offsetof(GameModeController, clearedAtSwitch) == 0x84 ? 1 : -1];
typedef char GameModeController_off_previousMode[offsetof(GameModeController, previousMode) == 0x88 ? 1 : -1];
typedef char GameModeController_off_baseRequest[offsetof(GameModeController, baseRequest) == 0x8C ? 1 : -1];
typedef char GameModeController_off_requestQueue[offsetof(GameModeController, requestQueue) == 0x9C ? 1 : -1];
typedef char GameModeController_off_field_0xAC[offsetof(GameModeController, field_0xAC) == 0xAC ? 1 : -1];
typedef char GameModeController_off_roofFade[offsetof(GameModeController, roofFade) == 0xB0 ? 1 : -1];
typedef char GameModeController_off_roofFadeValueCopy[offsetof(GameModeController, roofFadeValueCopy) == 0xD0 ? 1 : -1];
typedef char GameModeController_off_roofFadeFlag[offsetof(GameModeController, roofFadeFlag) == 0xD4 ? 1 : -1];
typedef char GameModeController_size[sizeof(GameModeController) == 0xD8 ? 1 : -1];
