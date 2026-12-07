#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GameModeLoading: verify and fix; every
// line is from what matched files prove.
#include "ArrivalPoint.h"
#include "GameMode.h"
#include "Messages/ClassInfo.h"
#include "Resources.h"
#include <stddef.h>
class GameModeData;
#ifdef GetClassInfo
#undef GetClassInfo // windows.h macros: they would rename the
                    // GetClassInfo/RegisterClass overrides (to ...A) and add
                    // two slots
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
class ArrivalPoint;
class CameraRig;
class GameModeLoadingState;
class Guard138;
namespace Messages
{
class ClassInfo;
}

class GameModeLoading : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo();   // override slot 0, 0x006C5920
    virtual SmartData::SmartObject *Clone();       // override slot 1, 0x006C6D00
    virtual void RegisterClass();                  // override slot 2, 0x006C6190
    virtual void RegisterMessageHandlers();        // override slot 3, 0x005BDCF0
    virtual ~GameModeLoading();                    // override slot 4, 0x006C6D70
    virtual bool AcceptData(GameModeData *data);           // override slot 5, 0x006C6D90
    virtual void Enter();                          // override slot 6, 0x006C5950
    virtual void Leave(int arg);                   // override slot 7, 0x006C5A00
    virtual void Update(float dt);                 // override slot 8, 0x006C9680
    virtual bool TakesData();                      // override slot 9, 0x004137C0
    virtual bool IsFinished();                     // override slot 11, 0x006C51E0
    virtual bool IsInterruptible();                // override slot 12, 0x006C58C0
    virtual unsigned short GetLoadKind();          // override slot 13, 0x006C58D0
    virtual bool SetLoadKind(unsigned short kind); // override slot 14, 0x006C63F0
    virtual bool ShouldUpdateLod();                // override slot 17, 0x006C58E0
    virtual bool RunsWorld()                       // override slot 18, Stub::ReturnFalse 0x005C5E80
    {
        return false;
    }
    virtual bool UpdatesModule();   // override slot 20, 0x005C5E80
    virtual void SetLodBandEdges(); // override slot 26, 0x0070AB10
    // virtual ~GameModeLoading();  // override slot 2 of the table at +8,
    // 0x006C58F0 (not declared: secondary table) virtual ~GameModeLoading();  //
    // override slot 1 of the table at +28, 0x006C5900 (not declared: secondary
    // table) virtual ~GameModeLoading();  // override slot 0 of the table at +32,
    // 0x006C5910 (not declared: secondary table)
    void AreaLoadSteps();                          // 0x006C8EF0
    void BeginFade();                              // 0x006C60F0
    void FailLoad(int code);                       // 0x006C5A60
    GameModeLoading(int a, CameraRig *b);               // 0x006C57C0
    GameModeLoading(const GameModeLoading &other); // 0x006C61E0
    bool IsAnyObjectLoading();                     // 0x006C6EE0
    void NotifyGuiLoadStarted();                   // 0x006C5EC0
    void PlaceParty();                             // 0x006C73C0
    bool ReadArrivalPoint(ArrivalPoint *ap);       // 0x006C7080
    void RegisterAreaToken();                      // 0x006C6FD0
    void ReleaseGraphicsCaches();                  // 0x006C5200
    void RemovePartyFromArea();                    // 0x006C8720
    void ResetWorldForLoad();                      // 0x006C5E40
    void SendLoadFrameRateTelemetry();             // 0x006C5EE0
    void SetScreen(int newScreen);                 // 0x006C5FE0
    void SwitchToArrivalArea();                    // 0x006C5C50
    void UpdateAreaListSwap();                     // 0x006C8800
    void UpdateAreaTransition();                   // 0x006C7380
    void UpdateGameLoad();                         // 0x006C76F0
    void UpdateLightLoading();                     // 0x006C8420
    bool UseWorldMapAsScreen();                    // 0x006C6060
    void Worker(float dt);                         // 0x006C6520

    unsigned short loadKind;     // +0x84 structs.csv
    char pad_0086[0xA];          // +0x86 nothing proves a field here
    ArrivalPoint arrivalPoint;   // +0x90
    GameModeLoadingState *state; // +0x130
    Resources loadingResources;  // +0x134
    union {
        char guard138[16]; // +0x138, type Guard138 has no real header yet: bytes
        struct
        {
            int guardArg;
            int loadPhase;
            unsigned long phaseStartTick;
            int loadEndTick;
        };
    };
    bool interruptible;               // +0x148
    unsigned char hasStartupOverride; // +0x149
    unsigned char saveFailed;         // +0x14A structs.csv
    bool updateLod;                   // +0x14B
    int screen;                       // +0x14C
    int loadStartTick;                // +0x150
};
typedef char GameModeLoading_off_loadKind[offsetof(GameModeLoading, loadKind) == 0x84 ? 1 : -1];
typedef char GameModeLoading_off_arrivalPoint[offsetof(GameModeLoading, arrivalPoint) == 0x90 ? 1 : -1];
typedef char GameModeLoading_off_state[offsetof(GameModeLoading, state) == 0x130 ? 1 : -1];
typedef char GameModeLoading_off_loadingResources[offsetof(GameModeLoading, loadingResources) == 0x134 ? 1 : -1];
typedef char GameModeLoading_off_guard138[offsetof(GameModeLoading, guard138) == 0x138 ? 1 : -1];
typedef char GameModeLoading_off_interruptible[offsetof(GameModeLoading, interruptible) == 0x148 ? 1 : -1];
typedef char GameModeLoading_off_hasStartupOverride[offsetof(GameModeLoading, hasStartupOverride) == 0x149 ? 1 : -1];
typedef char GameModeLoading_off_saveFailed[offsetof(GameModeLoading, saveFailed) == 0x14A ? 1 : -1];
typedef char GameModeLoading_off_updateLod[offsetof(GameModeLoading, updateLod) == 0x14B ? 1 : -1];
typedef char GameModeLoading_off_screen[offsetof(GameModeLoading, screen) == 0x14C ? 1 : -1];
typedef char GameModeLoading_off_loadStartTick[offsetof(GameModeLoading, loadStartTick) == 0x150 ? 1 : -1];
