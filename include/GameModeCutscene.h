#pragma once
#include "NoWinClassMacros.h"
// GameModeCutscene: a GameMode (sizeof 0xD8). Drafted by tools/gen_headers.py
// from the matched files.
#include "SmartData/Attribute.h"
#include "GameMode.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"
#include <stddef.h>
class CameraRig;
class CutscenePlayer;
namespace ECBase
{
class ECString;
}
namespace Messages
{
class ClassInfo;
}
class SkipCutsceneMessage;

class GameModeCutscene : public GameMode
{
  public:
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual int vf78(int arg);                                  // new slot 30, 0x00917480
    virtual int vf7C();                                         // new slot 31, 0x0079B310
    virtual int vf80(int arg);                                  // new slot 32, 0x00917480
    virtual int vf84();                                         // new slot 33, 0x0079B310
    virtual int vf88(int arg);                                  // new slot 34, 0x00917480
    virtual int vf8C();                                         // new slot 35, 0x0079B310
    virtual int vf90(int arg);                                  // new slot 36, 0x00917480
    virtual int vf94(int arg);                                  // new slot 37, 0x00917480
    virtual int vf98(int arg);                                  // new slot 38, 0x00917480
    virtual int vf9C(int arg);                                  // new slot 39, 0x00917480
    virtual int vfA0(int arg);                                  // new slot 40, 0x00917480
    virtual Messages::ClassInfo *GetClassInfo();                // override slot 0, 0x00692310
    virtual SmartData::SmartObject *Clone();                    // override slot 1, 0x006927B0
    virtual void RegisterClass();                               // override slot 2, 0x00692DA0
    virtual void RegisterMessageHandlers();                     // override slot 3, 0x00692D90
    virtual ~GameModeCutscene();                                // override slot 4, 0x00692820
    virtual bool AcceptData(void *data);                        // override slot 5, 0x00691D20
    virtual void Enter();                                       // override slot 6, 0x00692980
    virtual void Leave(int arg);                                // override slot 7, 0x00692450
    virtual void Update(float dt);                              // override slot 8, 0x00692C60
    virtual bool TakesData();                                   // override slot 9, 0x004137C0
    virtual bool IsFinished();                                  // override slot 11, 0x006922D0
    virtual bool ShouldUpdateLod();                             // override slot 17, 0x00692200
    virtual bool RunsWorld();                                   // override slot 18, 0x005C5E80
    virtual void SetLodBandEdges();                             // override slot 26, 0x00691E70
    virtual void UpdateCursorShape(float dt);                   // override slot 28, 0x0068CD50
    void ClearSubtitle(const ECBase::ECString &text);           // 0x006920B0
    GameModeCutscene(const GameModeCutscene &other);            // 0x00692340
    GameModeCutscene(int arg1, void *camera);                   // 0x00692840
    bool HandleMessage_SkipCutsceneMessage(void *m);            // body uses the raw parameter  // 0x00691D60
    int HasActor(unsigned int objectId);                        // 0x00691EE0
    void MarkFinished();                                        // 0x00691F40
    void RegisterHandler_SkipCutsceneMessage();                 // 0x00692720
    void SetSubtitle(const ECBase::ECString &text, bool hasVO); // 0x00691FF0

    float savedCameraPosition[3];                        // +0x84 structs.csv
    Quaternion savedCameraOrientation;                   // +0x90
    float savedCameraFov;                                // +0xA0
    SmartData::Attribute<ECBase::ECString> subtitleText; // +0xA4 structs.csv
    bool finished;                                       // +0xCC
    bool skipTelemetrySent;                              // +0xCD
    char pad_00CE[0x2];                                  // +0xCE nothing proves a field here
    CutscenePlayer *player;                              // +0xD0
    CutscenePlayer *pendingPlayer;                       // +0xD4

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::SkipCutsceneMessage &message);
};
typedef char GameModeCutscene_off_savedCameraPosition[offsetof(GameModeCutscene, savedCameraPosition) == 0x84 ? 1 : -1];
typedef char
    GameModeCutscene_off_savedCameraOrientation[offsetof(GameModeCutscene, savedCameraOrientation) == 0x90 ? 1 : -1];
typedef char GameModeCutscene_off_savedCameraFov[offsetof(GameModeCutscene, savedCameraFov) == 0xA0 ? 1 : -1];
typedef char GameModeCutscene_off_subtitleText[offsetof(GameModeCutscene, subtitleText) == 0xA4 ? 1 : -1];
typedef char GameModeCutscene_off_finished[offsetof(GameModeCutscene, finished) == 0xCC ? 1 : -1];
typedef char GameModeCutscene_off_skipTelemetrySent[offsetof(GameModeCutscene, skipTelemetrySent) == 0xCD ? 1 : -1];
typedef char GameModeCutscene_off_player[offsetof(GameModeCutscene, player) == 0xD0 ? 1 : -1];
typedef char GameModeCutscene_off_pendingPlayer[offsetof(GameModeCutscene, pendingPlayer) == 0xD4 ? 1 : -1];
typedef char GameModeCutscene_size_check[sizeof(GameModeCutscene) == 0xD8 ? 1 : -1];
