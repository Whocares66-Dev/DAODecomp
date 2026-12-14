#pragma once
// Conversation: one running conversation (the dialog state: g_conversation
// users, GameModeDialog). The one definition of the class. From the exe: 0xA0
// bytes (0x0068CF02 pushes 0xA0 before operator new, then the constructor
// 0x007F1850); no virtual functions. Members are the constructor's stores and
// the functions named at them.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "LocString.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include "ConversationFile.h"

class CCObject;
class CCCreature;
class CutscenePlayer;

class Conversation
{
  public:
    enum DialogueLineResult
    {
        DialogueFailed = -1,
        DialoguePassed,
        DialogueShown
    };

    class Participant
    {
      public:
        Participant() : objectId(-1), bound(0), marked(0), poseId(-1), poseTime(0.0f), ambientAnimPattern(-1)
        {
        }
        unsigned int objectId;
        unsigned char bound;
        unsigned char marked;
        // +6 and +7: padding
        int poseId;
        float poseTime;
        int ambientAnimPattern;
    };
    void AddParticipant(unsigned int objectId);                      // 0x007F19E0
    bool Advance(int reply);                                         // 0x007F1910
    void ApplyLineActiveSwitches(int line, int phase);               // 0x007F0620
    bool BeginOnce();                                                // 0x007EED30
    static void BindObjectForScene(CCObject *object);                // 0x007F2460
    static void BindObjectForSceneByObjectId(unsigned int objectId); // 0x007F27D0
    bool BindParticipant(unsigned int objectId);                     // 0x007F1E90
    static void BuildVoiceOverName(int lineStrref, const ECBase::ECString &bankName, ECBase::ECString *outEventPath,
                                   ECBase::ECString *outLineName);     // 0x007F2B70
    Conversation();                                                    // 0x007F1850
    Participant *FindParticipant(unsigned int participantId);          // 0x007EF400
    int FirstAvailable(unsigned int count, const unsigned int *lines); // 0x007F1100
    int FirstAvailableReply(unsigned int count,
                            const unsigned int *lines);    // 0x007F11F0
    int FirstAvailableStart();                             // 0x007F14D0
    int GetAnimation(unsigned int line);                   // 0x007F0050
    int GetLineCount();                                    // 0x007F0010
    int GetLineIcon(int lineIndex);                        // 0x007F0120
    LocString GetLineLocString(unsigned int line);         // 0x007F00F0
    ECBase::ECString GetResRef();                          // 0x0068CAE0
    const wchar_t *GetLineSlideShowTexture(int lineIndex); // 0x007F01C0
    const wchar_t *GetLineSpeakerTag(int lineIndex);       // 0x007F03D0
    const wchar_t *GetLineStageName(int lineIndex);        // 0x007F0170
    const wchar_t *GetVOBank();                            // 0x0068CFD0
    bool HasParticipant(unsigned int objectId);            // 0x007F0930
    bool IsLineAvailable(unsigned int line);               // 0x007F0D30
    bool IsLineNoVOIngame(unsigned int lineIndex);         // 0x0068D8A0
    bool LeaveDialogueMode(bool endConversation);          // 0x007EED70
    unsigned int LineListener(unsigned int index);         // 0x007F02F0
    unsigned int LineSpeaker(unsigned int lineIndex);      // 0x007F0210
    CutscenePlayer *MakeLineCutscene(int lineId);          // 0x007F0960
    void MarkLineSeenInGame(int line);                     // 0x007F1700
    void MarkLineUsedThisConversation(unsigned int line);  // 0x007F1640
    void OnMissingSpeaker(int line);                       // 0x00455850 (folded Stub::NoOp_4)
    void MarkParticipantForRemoval(unsigned int objectId); // 0x007F0770
    unsigned char Open(unsigned int ownerId, unsigned int otherId, const ECBase::ECString *dlgName); // 0x007EF310
    bool OfferReplies(int line);                                                                     // 0x007F1A40
    bool GetRevertAnim(unsigned int line);                                                           // 0x007F00A0
    bool PlayLine(int line);                                                                         // 0x007F1EF0
    bool PlayStartLine();                                                                            // 0x007F2370
    bool PlotConditionHolds(const ECBase::ECString &plotGuid, int flag,
                            bool expected);                              // 0x007EF090
    bool ReleaseAllParticipants(bool onlyMarked);                        // 0x007F0870
    static void __cdecl ReleaseObjectFromScene(CCObject *param_1);       // 0x007F2800
    static void ReleaseObjectFromSceneByObjectId(unsigned int objectId); // 0x007F2D50
    bool ReleaseParticipant(unsigned int objectId);                      // 0x007F0790
    void RemoveMarkedParticipants();                                     // 0x007F12E0
    void RemoveParticipant(unsigned int creatureId);                     // 0x007F1370
    static int __cdecl ResolveObjectTag(const ECBase::ECString &tag, int ownerId, int includeInactive, int index,
                                        unsigned char *foundFlag); // 0x007F2D80
    bool RunAction(const wchar_t *script, int scriptParameter, const wchar_t *plotGuid, int plotFlag,
                   unsigned char plotValue);                       // 0x007EEDC0
    bool RunLineAction(int line);                                  // 0x007F0560
    bool RunLineConditionScript(int line);                         // 0x007F0420
    static void __cdecl SendAmbientContinue(CCCreature *creature); // 0x007F26F0
    bool Start();                                                  // 0x007F2210
    bool WasLineSeenInGame(int line);                              // 0x007F0C80
    bool WasLineUsedThisConversation(unsigned int line);           // 0x007F05B0
    ~Conversation();                                               // 0x007F0F50

    ECBase::ECString name;                        // +0x0: 0x007F1879
    Resources resourceHandle;                     // +0x1C: Stub::ClearDword_0x0 0x007F1887 (a
                                                  // Resources handle)
    ConversationFile dlgImage;                    // +0x20: the conversation file view (image pointer and byte size)
    unsigned int ownerId;                         // +0x28 (structs.csv)
    unsigned int otherId;                         // +0x2C
    unsigned int playerId;                        // +0x30
    bool dialogueModeEntered;                     // +0x34
    unsigned char ambient;                        // +0x35
    int currentLine;                              // +0x38
    int startLine;                                // +0x3C
    int startStrref;                              // +0x40
    ECBase::ECString unk44;                       // +0x44: 0x007F18B5
    ECBase::ECDynArray<unsigned int> usedLines;   // +0x60: 0x007F18C3
    ECBase::ECDynArray<Participant> participants; // +0x70: 0x007F18D1
    Math::Vector4f cameraTurnOffset;              // +0x80: 0x007F18D8 fst x3 (x, y, z), movaps by its users
    int passedLineCount;                          // +0x90
    bool ending;                                  // +0x94: 0x007F18EC
    int unk98;                                    // +0x98
    int unk9C;                                    // +0x9C
};
