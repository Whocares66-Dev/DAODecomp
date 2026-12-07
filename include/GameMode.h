#pragma once
class ShowPartyPickerMessage;
#include "NoWinClassMacros.h"
// GameMode: base of the game modes (explore, dialog, loading ...). RTTI base
// SmartData::SmartObject at +0; constructor 0x00694210, copy constructor
// 0x0064D260, sizeof 0x84 (data/structs.csv: operator new 0x84 in
// GameMode::Clone 0x0064D3A0), vftable 0x00B06DE4 with 30 slots. The derived
// modes are 0x700 bytes.
#include "SmartData/SmartObject.h"
class CameraRig;
class CCCreature;
class NextPageMessage;
class PrevPageMessage;
class GameMode : public SmartData::SmartObject
{
  public:
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassInfo() throw(); // 0x0064CAF0
    virtual Messages::ClassInfo *GetClassInfo();           // slot 0, 0x0064D2E0
    virtual SmartData::SmartObject *Clone();               // slot 1, 0x0064D3A0
    virtual void RegisterClass();                          // slot 2, 0x0064D410
    virtual void RegisterMessageHandlers();                // slot 3, 0x00694C20
    virtual ~GameMode();                                   // slot 4, 0x0064D2F0
    virtual bool AcceptData(void *data);                   // 0x006942A0
    virtual void Enter();                                  // 0x00694AE0
    virtual void Leave(int arg);                           // 0x006945A0
    virtual void Update(float dt);                         // 0x00694640
    virtual bool TakesData();                              // slot 9, +0x24
    virtual bool IsBaseMode();                             // slot 10, +0x28
    virtual bool IsFinished();
    virtual bool IsInterruptible();
    virtual unsigned short GetLoadKind(); // 0x0064D250
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused); // 0x006946E0
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual bool RunsWorld();            // slot 18, +0x48
    virtual bool RunsPerception();       // slot 19, +0x4C
    virtual bool UpdatesModule();        // slot 20, +0x50
    virtual bool RunsAmbientDialog();    // slot 21, +0x54
    virtual void UpdateCamera(float dt); // 0x006942C0
    virtual void GetCameraPose(void *outPosition, void *outOrientation);
    virtual void RetargetCamera();
    virtual int IsInTargetingMode();
    virtual void SetLodBandEdges(); // 0x006942E0
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt); // 0x00694800
    virtual void UpdateInputContext();        // 0x00694730

    GameMode(const GameMode &other);                             // 0x0064D260
    GameMode(int arg1, void *camera);                            // 0x00694210
    bool HandleMessage(const ::ShowPartyPickerMessage &message); // 0x007183A0
    bool HandleMessage_NextPageMessage(void *message);           // 0x00722AE0 (folded Stub::ReturnTrue_4)
    bool HandleMessage_PrevPageMessage(void *message);           // 0x00722AE0 (folded Stub::ReturnTrue_4)
    void ProcessGUIRequest();                                    // 0x006949A0
    void RegisterHandler_NextPageMessage();                      // 0x006949E0
    void RegisterHandler_PrevPageMessage();                      // 0x00694A60
    static void ResetTimeInModes();                              // 0x00694340
    static void SendTimeInModesTelemetry();                      // 0x00694390
    static unsigned int s_timeInModes[13];                       // 0x00C35140 (bss)
    static const float s_idleCursorSeconds;                      // 0x00B0EB34 (rdata)
    void UpdateIdleCursor(float dt);                             // 0x00694880

    CameraRig *cameraRig;     // +0x58
    int modeNumber;           // +0x5C
    unsigned char field_0x60; // +0x60
    char pad_0061[3];
    int positionBlendFlag;        // +0x64
    unsigned char disablesSaving; // +0x68
    unsigned char enablesSaving;  // +0x69
    char pad_006A[2];
    float field_0x6C;       // +0x6C
    unsigned int enterTime; // +0x70
    float idleTime;         // +0x74
    // the cursor axis last read (Input::AxisPair 0x2B); the constructor
    // 0x00694210 zeroes it before the body
    struct AxisPair
    {
        int x;
        int y;
    };
    struct AxisPosition : AxisPair
    {
        AxisPosition()
        {
            x = 0;
            y = 0;
        }
    };
    AxisPosition lastAxis; // +0x78
    char field_0x80;       // +0x80
    char pad_0081[3];

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::NextPageMessage &message);
    bool HandleMessage(const ::PrevPageMessage &message);
};
typedef char GameMode_size_check[sizeof(GameMode) == 0x84 ? 1 : -1];

CCCreature *GetControlledCreature(); // 0x00694990
