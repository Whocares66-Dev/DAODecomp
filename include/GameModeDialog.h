#pragma once
#include "NoWinClassMacros.h"
// GameModeDialog: a GameMode (sizeof 0x320). Drafted by tools/gen_headers.py
// from the matched files.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECString.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "Multithreading/SynchSafePointer.h"
#include "AIMaster.h"
#include "ConversationData.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "Game/ScriptConstants.h"
#include "Quaternion.h"
#include <list>
#include <string>
#include <vector>
#include <stddef.h>
class GameModeData;
class CameraRig;
class Conversation;
class CutscenePlayer;
namespace Messages
{
class ClassInfo;
}
class SelectResponseMessage;
class SkipDialogMessage;
namespace Animation
{
class AnimationTree;
}
namespace Renderer
{
class FrameBufferEffect;
}

class GameModeDialog : public GameMode
{
  public:
    static GameModeDialog *FromController(GameModeController &controller)
    {
        return static_cast<GameModeDialog *>(controller.modes[ScriptConst::GM_DIALOG]);
    }

    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual int vf78(int arg);                                   // new slot 30, 0x00917480 (the shared
                                                                 // Stub::ReturnOne_4: mov eax,1; ret 4)
    virtual Messages::ClassInfo *GetClassInfo();                 // override slot 0, 0x0068F0C0
    virtual SmartData::SmartObject *Clone();                     // override slot 1, 0x00691C80
    virtual void RegisterClass();                                // override slot 2, 0x0068F2A0
    virtual void RegisterMessageHandlers();                      // override slot 3, 0x0068F280
    virtual ~GameModeDialog();                                   // override slot 4, 0x0068FA50
    virtual bool AcceptData(GameModeData *data);                 // override slot 5, 0x0068FDA0
    virtual void Enter();                                        // override slot 6, 0x0068FE40
    virtual void Leave(int arg);                                 // override slot 7, 0x006910D0
    virtual void Update(float dt);                               // override slot 8, 0x0068DDD0
    virtual bool TakesData();                                    // override slot 9, 0x004137C0
    virtual bool IsFinished();                                   // override slot 11, 0x00561A60
    virtual bool ShouldUpdateLod();                              // override slot 17, 0x00692200
    virtual void UpdateCursorShape(float dt);                    // override slot 28, 0x0068CD50
    void AbortConversation();                                    // 0x0068F470
    bool BeginConversation();                                    // 0x006913E0
    void AddKeptCreature(unsigned int creatureId);               // 0x0068F820
    void AddResponse(int reply_index);                           // 0x00690810
    void DeactivateHostiles();                                   // 0x0068F6B0
    void EndConversation(Conversation *conversation);            // 0x0068F640
    GameModeDialog(GameModeController *arg1, CameraRig *camera); // 0x00690E70
    GameModeDialog(const GameModeDialog &other);                 // 0x006918F0
    CCCreature *GetCameraPartner();                              // 0x0068D270
    CCCreature *GetHeroCreature();                               // 0x0068CFA0
    ECBase::ECString GetReplyIconLabel(int icon);                // 0x0068CD80
    void InitDepthOfField();                                     // 0x0068FA70
    void InvokeConversationOnNPCLineFinished();                  // 0x0068CC60
    bool IsParticipant(unsigned int creatureId);                 // 0x0068CC30
    bool IsPointInBounds(float *xy);                             // 0x0068CCF0
    void MarkFinished();                                         // 0x0068D810
    bool QueueReply(unsigned int index);                         // 0x0068D020
    void ReactivateHostiles();                                   // 0x0068F7A0
    void ResetConversationState();                               // 0x0068F420
    void SetNPCLine(const ECBase::ECString &text, bool hasVO);   // 0x0068CED0
    void ShowLine(unsigned int speakerId, int lineId);           // 0x0068E250
    void ShowResponses(ECBase::ECDynArray<unsigned int> *replies,
                       bool continueWaits); // 0x00690B70
    void PlaceDialogueCamera();             // 0x0068D4B0
    bool TakeReply(int index);              // 0x0068D8F0

    ConversationData conversationData;                    // +0x84
    ObjectId speakerId;                                   // +0x16C structs.csv
    ObjectId ownerId;                                     // +0x170 structs.csv
    int shownLine;                                        // +0x174
    int unk178;                                           // +0x178
    int unk17C;                                           // +0x17C
    Math::Vector4f savedCameraPosition;                   // +0x180
    Quaternion savedCameraOrientation;                    // +0x190
    float savedCameraFov;                                 // +0x1A0
    ECBase::ECDynArray<unsigned int> offeredReplies;      // +0x1A4 structs.csv
    bool continueWaitsForClick;                           // +0x1B4
    char unk1B5;                                          // +0x1B5
    char unk1B6;                                          // +0x1B6
    char unk1B7;                                          // +0x1B7
    ECBase::ECDynArray<unsigned int> deactivatedHostiles; // +0x1B8 structs.csv
    Conversation *conversation;                           // +0x1C8
    Conversation *pendingConversation;                    // +0x1CC
    ECBase::ECString conversationName;                    // +0x1D0
    ECBase::ECString soundProjectName;                    // +0x1EC
    CutscenePlayer *lineCutscene;                         // +0x208
    bool lineHasCut;                                      // +0x20C
    bool forced;                                          // +0x20D
    char unk20E;                                          // +0x20E
    char unk20F;                                          // +0x20F
    Vector3f cameraPosition210;                           // +0x210
    Quaternion cameraOrientation220;                      // +0x220
    float f230;                                           // +0x230
    char f234;                                            // +0x234
    bool wasPaused;                                       // +0x235
    char unk236;                                          // +0x236
    char unk237;                                          // +0x237
    ECBase::ECString areaResRef;                          // +0x238
    int queuedReply;                                      // +0x254
    float inputLockout;                                   // +0x258
    // Unused 8-byte-entry hash maps (only default/copy-constructed and destroyed in DAOrigins.exe).
    // Must not be ECHashMap<unsigned, unsigned>, which collides with Gff4::FlatFile::RefMap
    // (instantiated in Bucket B by Morph.cpp -> 0x00A2B6A0); GOG binds GameModeDialog's maps to
    // Bucket A 0x00749F20 / 0x006FEAB0 / 0x0068F300, folded with CAmbientDialogManager::entries.
    ECBase::ECHashMap<unsigned, int, ECBase::ECHashParams<unsigned> > idMap25C; // +0x25C
    ECBase::ECHashMap<unsigned, int, ECBase::ECHashParams<unsigned> > idMap28C; // +0x28C
    bool finished;                                                              // +0x2BC
    bool guiShown;                                                              // +0x2BD
    bool began;                                                                 // +0x2BE
    unsigned char unk2BF;                                                       // +0x2BF
    int npcLine;                                                                // +0x2C0
    float lineTimer;                                                            // +0x2C4
    bool revertAnim;                                                            // +0x2C8
    bool cancelFade; // +0x2C9 (StopVoice cancel-fade arg; lineSkippedOnce is the skipped flag)
    char unk2CA;     // +0x2CA
    char unk2CB;     // +0x2CB
    Renderer::FrameBufferEffect *depthOfFieldEffect;                    // +0x2CC
    Vector3f boundsMin;                                                 // +0x2D0 structs.csv
    Vector3f boundsMax;                                                 // +0x2E0 structs.csv
    ECBase::ECDynArray<unsigned int> keptCreatures;                     // +0x2F0
    Multithreading::SynchSafePointer<Animation::AnimationTree> syncPtr; // +0x300
    bool leaving;                                                       // +0x308
    bool lineSkippedOnce;                                               // +0x309
    char unk30A;                                                        // +0x30A
    char unk30B;                                                        // +0x30B
    unsigned int skippedCount;                                          // +0x30C
    unsigned int watchedCount;                                          // +0x310

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::SelectResponseMessage &message);
    bool HandleMessage(const ::SkipDialogMessage &message);
};
