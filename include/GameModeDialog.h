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
#include "Multithreading/SynchSafePointer.h"
#include "AIMaster.h"
#include "ConversationData.h"
#include "GameMode.h"
#include "Quaternion.h"
#include <list>
#include <string>
#include <vector>
#include <stddef.h>
class Buf;
class Conversation;
class CutscenePlayer;
class UIntVec;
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
    DAO_DECLARE_CLASS_INFO(GameMode::StaticClassInfo())
    virtual int vf78(int arg);                        // new slot 30, 0x00917480 (the shared
                                                      // Stub::ReturnOne_4: mov eax,1; ret 4)
    virtual Messages::ClassInfo *GetClassInfo();      // override slot 0, 0x0068F0C0
    virtual SmartData::SmartObject *Clone();          // override slot 1, 0x00691C80
    virtual int RegisterClass();                      // override slot 2, 0x0068F2A0
    virtual void RegisterMessageHandlers();           // override slot 3, 0x0068F280
    virtual ~GameModeDialog();                        // override slot 4, 0x0068FA50
    virtual bool AcceptData(void *data);              // override slot 5, 0x0068FDA0
    virtual void Enter();                             // override slot 6, 0x0068FE40
    virtual void Leave(int arg);                      // override slot 7, 0x006910D0
    virtual void Update(float dt);                    // override slot 8, 0x0068DDD0
    virtual bool TakesData();                         // override slot 9, 0x004137C0
    virtual bool IsFinished();                        // override slot 11, 0x00561A60
    virtual bool ShouldUpdateLod();                   // override slot 17, 0x00692200
    virtual void UpdateCursorShape(float dt);         // override slot 28, 0x0068CD50
    void AbortConversation();                         // 0x0068F470
    bool BeginConversation();                         // 0x006913E0
    void AddKeptCreature(unsigned int creatureId);    // 0x0068F820
    void AddResponse(int reply_index);                // 0x00690810
    void DeactivateHostiles();                        // 0x0068F6B0
    void EndConversation(Conversation *conversation); // 0x0068F640
    GameModeDialog(int arg1, void *camera);           // 0x00690E70
    GameModeDialog(const GameModeDialog &other);      // 0x006918F0
    void *GetCameraPartner();                         // 0x0068D270
    void *GetHeroCreature();                          // 0x0068CFA0
    ECBase::ECString GetReplyIconLabel(int icon);     // 0x0068CD80
    bool HandleMessage_SelectResponseMessage(const ::SelectResponseMessage &message); // 0x0068D050
    void InitDepthOfField();                                                          // 0x0068FA70
    void InvokeConversationOnNPCLineFinished();                                       // 0x0068CC60
    bool IsParticipant(unsigned int creatureId);                                      // 0x0068CC30
    bool IsPointInBounds(float *xy);                                                  // 0x0068CCF0
    void MarkFinished();                                                              // 0x0068D810
    bool QueueReply(unsigned int index);                                              // 0x0068D020
    void ReactivateHostiles();                                                        // 0x0068F7A0
    void RegisterHandler_SelectResponseMessage();                                     // 0x0068F0F0
    void RegisterHandler_SkipDialogMessage();                                         // 0x0068F1F0
    void ResetConversationState();                                                    // 0x0068F420
    void SetNPCLine(const ECBase::ECString &text, bool hasVO);                        // 0x0068CED0
    void ShowLine(unsigned int speakerId, int lineId);                                // 0x0068E250
    void ShowResponses(std::vector<unsigned int> *replies,
                       bool continueWaits);                                   // 0x00690B70
    void PlaceDialogueCamera();                                               // 0x0068D4B0
    bool TakeReply(int index);                                                // 0x0068D8F0
    bool HandleMessage_SkipDialogMessage(const ::SkipDialogMessage &message); // 0x0068DC10

    ConversationData conversationData;                                               // +0x84
    ObjectId speakerId;                                                              // +0x16C structs.csv
    ObjectId ownerId;                                                                // +0x170 structs.csv
    int shownLine;                                                                   // +0x174
    int unk178;                                                                      // +0x178
    int unk17C;                                                                      // +0x17C
    Math::Vector4f savedCameraPosition;                                              // +0x180
    Quaternion savedCameraOrientation;                                               // +0x190
    float savedCameraFov;                                                            // +0x1A0
    ECBase::ECDynArray<unsigned int> offeredReplies;                                 // +0x1A4 structs.csv
    bool continueWaitsForClick;                                                      // +0x1B4
    char unk1B5;                                                                     // +0x1B5
    char unk1B6;                                                                     // +0x1B6
    char unk1B7;                                                                     // +0x1B7
    ECBase::ECDynArray<unsigned int> deactivatedHostiles;                            // +0x1B8 structs.csv
    Conversation *conversation;                                                      // +0x1C8
    Conversation *pendingConversation;                                               // +0x1CC
    ECBase::ECString conversationName;                                               // +0x1D0
    ECBase::ECString soundProjectName;                                               // +0x1EC
    CutscenePlayer *lineCutscene;                                                    // +0x208
    bool lineHasCut;                                                                 // +0x20C
    bool forced;                                                                     // +0x20D
    char unk20E;                                                                     // +0x20E
    char unk20F;                                                                     // +0x20F
    Math::Vector4f cameraPosition210;                                                // +0x210
    Quaternion cameraOrientation220;                                                 // +0x220
    float f230;                                                                      // +0x230
    char f234;                                                                       // +0x234
    bool wasPaused;                                                                  // +0x235
    char unk236;                                                                     // +0x236
    char unk237;                                                                     // +0x237
    ECBase::ECString areaResRef;                                                     // +0x238
    int queuedReply;                                                                 // +0x254
    float inputLockout;                                                              // +0x258
    ECBase::ECHashMap<unsigned, unsigned, ECBase::ECHashParams<unsigned> > idMap25C; // +0x25C
    ECBase::ECHashMap<unsigned, unsigned, ECBase::ECHashParams<unsigned> > idMap28C; // +0x28C
    bool finished;                                                                   // +0x2BC
    bool guiShown;                                                                   // +0x2BD
    bool began;                                                                      // +0x2BE
    unsigned char unk2BF;                                                            // +0x2BF
    int npcLine;                                                                     // +0x2C0
    float lineTimer;                                                                 // +0x2C4
    bool revertAnim;                                                                 // +0x2C8
    bool skipped;                                                                    // +0x2C9
    char unk2CA;                                                                     // +0x2CA
    char unk2CB;                                                                     // +0x2CB
    Renderer::FrameBufferEffect *depthOfFieldEffect;                                 // +0x2CC
    Math::Vector4f boundsMin;                                                        // +0x2D0 structs.csv
    Math::Vector4f boundsMax;                                                        // +0x2E0 structs.csv
    ECBase::ECDynArray<unsigned int> keptCreatures;                                  // +0x2F0
    Multithreading::SynchSafePointer<Animation::AnimationTree> syncPtr;              // +0x300
    bool leaving;                                                                    // +0x308
    bool lineSkippedOnce;                                                            // +0x309
    char unk30A;                                                                     // +0x30A
    char unk30B;                                                                     // +0x30B
    unsigned int skippedCount;                                                       // +0x30C
    unsigned int watchedCount;                                                       // +0x310

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::SelectResponseMessage &message);
    bool HandleMessage(const ::SkipDialogMessage &message);
};
typedef char GameModeDialog_off_conversationData[offsetof(GameModeDialog, conversationData) == 0x84 ? 1 : -1];
typedef char GameModeDialog_off_speakerId[offsetof(GameModeDialog, speakerId) == 0x16C ? 1 : -1];
typedef char GameModeDialog_off_ownerId[offsetof(GameModeDialog, ownerId) == 0x170 ? 1 : -1];
typedef char GameModeDialog_off_shownLine[offsetof(GameModeDialog, shownLine) == 0x174 ? 1 : -1];
typedef char GameModeDialog_off_unk178[offsetof(GameModeDialog, unk178) == 0x178 ? 1 : -1];
typedef char GameModeDialog_off_unk17C[offsetof(GameModeDialog, unk17C) == 0x17C ? 1 : -1];
typedef char GameModeDialog_off_savedCameraPosition[offsetof(GameModeDialog, savedCameraPosition) == 0x180 ? 1 : -1];
typedef char
    GameModeDialog_off_savedCameraOrientation[offsetof(GameModeDialog, savedCameraOrientation) == 0x190 ? 1 : -1];
typedef char GameModeDialog_off_savedCameraFov[offsetof(GameModeDialog, savedCameraFov) == 0x1A0 ? 1 : -1];
typedef char GameModeDialog_off_offeredReplies[offsetof(GameModeDialog, offeredReplies) == 0x1A4 ? 1 : -1];
typedef char
    GameModeDialog_off_continueWaitsForClick[offsetof(GameModeDialog, continueWaitsForClick) == 0x1B4 ? 1 : -1];
typedef char GameModeDialog_off_unk1B5[offsetof(GameModeDialog, unk1B5) == 0x1B5 ? 1 : -1];
typedef char GameModeDialog_off_unk1B6[offsetof(GameModeDialog, unk1B6) == 0x1B6 ? 1 : -1];
typedef char GameModeDialog_off_unk1B7[offsetof(GameModeDialog, unk1B7) == 0x1B7 ? 1 : -1];
typedef char GameModeDialog_off_deactivatedHostiles[offsetof(GameModeDialog, deactivatedHostiles) == 0x1B8 ? 1 : -1];
typedef char GameModeDialog_off_conversation[offsetof(GameModeDialog, conversation) == 0x1C8 ? 1 : -1];
typedef char GameModeDialog_off_pendingConversation[offsetof(GameModeDialog, pendingConversation) == 0x1CC ? 1 : -1];
typedef char GameModeDialog_off_conversationName[offsetof(GameModeDialog, conversationName) == 0x1D0 ? 1 : -1];
typedef char GameModeDialog_off_soundProjectName[offsetof(GameModeDialog, soundProjectName) == 0x1EC ? 1 : -1];
typedef char GameModeDialog_off_lineCutscene[offsetof(GameModeDialog, lineCutscene) == 0x208 ? 1 : -1];
typedef char GameModeDialog_off_lineHasCut[offsetof(GameModeDialog, lineHasCut) == 0x20C ? 1 : -1];
typedef char GameModeDialog_off_forced[offsetof(GameModeDialog, forced) == 0x20D ? 1 : -1];
typedef char GameModeDialog_off_unk20E[offsetof(GameModeDialog, unk20E) == 0x20E ? 1 : -1];
typedef char GameModeDialog_off_unk20F[offsetof(GameModeDialog, unk20F) == 0x20F ? 1 : -1];
typedef char GameModeDialog_off_cameraPosition210[offsetof(GameModeDialog, cameraPosition210) == 0x210 ? 1 : -1];
typedef char GameModeDialog_off_cameraOrientation220[offsetof(GameModeDialog, cameraOrientation220) == 0x220 ? 1 : -1];
typedef char GameModeDialog_off_f230[offsetof(GameModeDialog, f230) == 0x230 ? 1 : -1];
typedef char GameModeDialog_off_f234[offsetof(GameModeDialog, f234) == 0x234 ? 1 : -1];
typedef char GameModeDialog_off_wasPaused[offsetof(GameModeDialog, wasPaused) == 0x235 ? 1 : -1];
typedef char GameModeDialog_off_unk236[offsetof(GameModeDialog, unk236) == 0x236 ? 1 : -1];
typedef char GameModeDialog_off_unk237[offsetof(GameModeDialog, unk237) == 0x237 ? 1 : -1];
typedef char GameModeDialog_off_areaResRef[offsetof(GameModeDialog, areaResRef) == 0x238 ? 1 : -1];
typedef char GameModeDialog_off_queuedReply[offsetof(GameModeDialog, queuedReply) == 0x254 ? 1 : -1];
typedef char GameModeDialog_off_inputLockout[offsetof(GameModeDialog, inputLockout) == 0x258 ? 1 : -1];
typedef char GameModeDialog_off_idMap25C[offsetof(GameModeDialog, idMap25C) == 0x25C ? 1 : -1];
typedef char GameModeDialog_off_idMap28C[offsetof(GameModeDialog, idMap28C) == 0x28C ? 1 : -1];
typedef char GameModeDialog_off_finished[offsetof(GameModeDialog, finished) == 0x2BC ? 1 : -1];
typedef char GameModeDialog_off_guiShown[offsetof(GameModeDialog, guiShown) == 0x2BD ? 1 : -1];
typedef char GameModeDialog_off_began[offsetof(GameModeDialog, began) == 0x2BE ? 1 : -1];
typedef char GameModeDialog_off_unk2BF[offsetof(GameModeDialog, unk2BF) == 0x2BF ? 1 : -1];
typedef char GameModeDialog_off_npcLine[offsetof(GameModeDialog, npcLine) == 0x2C0 ? 1 : -1];
typedef char GameModeDialog_off_lineTimer[offsetof(GameModeDialog, lineTimer) == 0x2C4 ? 1 : -1];
typedef char GameModeDialog_off_revertAnim[offsetof(GameModeDialog, revertAnim) == 0x2C8 ? 1 : -1];
typedef char GameModeDialog_off_skipped[offsetof(GameModeDialog, skipped) == 0x2C9 ? 1 : -1];
typedef char GameModeDialog_off_unk2CA[offsetof(GameModeDialog, unk2CA) == 0x2CA ? 1 : -1];
typedef char GameModeDialog_off_unk2CB[offsetof(GameModeDialog, unk2CB) == 0x2CB ? 1 : -1];
typedef char GameModeDialog_off_depthOfFieldEffect[offsetof(GameModeDialog, depthOfFieldEffect) == 0x2CC ? 1 : -1];
typedef char GameModeDialog_off_boundsMin[offsetof(GameModeDialog, boundsMin) == 0x2D0 ? 1 : -1];
typedef char GameModeDialog_off_boundsMax[offsetof(GameModeDialog, boundsMax) == 0x2E0 ? 1 : -1];
typedef char GameModeDialog_off_keptCreatures[offsetof(GameModeDialog, keptCreatures) == 0x2F0 ? 1 : -1];
typedef char GameModeDialog_off_syncPtr[offsetof(GameModeDialog, syncPtr) == 0x300 ? 1 : -1];
typedef char GameModeDialog_off_leaving[offsetof(GameModeDialog, leaving) == 0x308 ? 1 : -1];
typedef char GameModeDialog_off_lineSkippedOnce[offsetof(GameModeDialog, lineSkippedOnce) == 0x309 ? 1 : -1];
typedef char GameModeDialog_off_unk30A[offsetof(GameModeDialog, unk30A) == 0x30A ? 1 : -1];
typedef char GameModeDialog_off_unk30B[offsetof(GameModeDialog, unk30B) == 0x30B ? 1 : -1];
typedef char GameModeDialog_off_skippedCount[offsetof(GameModeDialog, skippedCount) == 0x30C ? 1 : -1];
typedef char GameModeDialog_off_watchedCount[offsetof(GameModeDialog, watchedCount) == 0x310 ? 1 : -1];
typedef char GameModeDialog_size_check[sizeof(GameModeDialog) == 0x320 ? 1 : -1];
