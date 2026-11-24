#pragma once
#include <string>
#include "ECBase/ECDynArray.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"

namespace ECBase { class ECString; }
namespace EC { namespace Cutscene { class Actor; } }
namespace Gff4 { class Block; }
class Conversation;

// The cutscene player. A class (BindRecord is nested in it); size 0x250 (operator new in Conversation::MakeLineCutscene
// 0x007F09D2), no vftable. Offsets from the address library's structs.csv; members not used by decompiled code yet, or
// whose string/container type is not settled, are kept as bytes at their offsets.
// Note: include/CutscenePlayer/BindRecord.h is an older stand-in (CutscenePlayer as a namespace, its own ECDynArray);
// this header is the class.
class CutscenePlayer {
public:
    // One object bound to a cutscene actor. Size 0x4C (operator new in BindObjectToActor 0x007E3133).
    struct BindRecord {
        unsigned int objectId;        // +0x00
        float position[3];            // +0x04
        float facing[3];              // +0x10
        float finalPos[3];            // +0x1C
        float finalOri[4];            // +0x28 Quaternion
        bool putBack;                 // +0x38
        char pad39[3];
        char animationTreeNames[0x10];  // +0x3C vector of strings (type not settled)
    };

    // 0x007E26E0, ret 4: the name is assigned to the string at +0x2C (ECString::operator=) and looked up with
    // Resources::Find. GameModeCutsceneData::Create 0x00692150 news 0x250 bytes and calls it.
    CutscenePlayer(const ECBase::ECString& name);
    // 0x007E10A0: out of line (11 callers; no vftable, so no deleting destructor).
    ~CutscenePlayer();

    bool IsObjectBound(unsigned int objectId);  // 0x007D05B0
    // 0x007D2AA0, ret 4: the tag's length is read at +0x14 and the tag passed to CCArea::FindNearestNamedEntry;
    // GameModeLoading's area steps (0x006C8EF0) pass EclipseGame's stage ECString.
    bool SetStageByTag(const ECBase::ECString& tag);
    // 0x007E3390, ret 0xC: binds the object to the actor of that tag (ScriptCommand::LOADCUTSCENE 0x0066D230 passes
    // an ECString copy of each string of its first array, the id from the second, and true).
    bool BindObjectIdToActorByTag(const ECBase::ECString& tag, int objectId, bool putBack);
    EC::Cutscene::Actor* FindActorJumpedToPlaceAt(const ECBase::ECString& tag, float time);  // 0x007D0360
    EC::Cutscene::Actor* FindActorById(int actorId);                                        // 0x007D0470
    bool LoadSoundProject(const std::wstring& name);                                        // 0x007D8140
    void ApplyHenchmanActions();                                                            // 0x007DF120

    void* area;                       // +0x000 CCArea*
    float fps;                        // +0x004
    float runTime;                    // +0x008
    float clock;                      // +0x00C
    char unk010[0x94 - 0x10];         // +0x010 (accumulator, last frame, scene, view, ... see structs.csv)
    int state;                        // +0x094: 2 in the constructor, 0 after Load, 6 when Load fails
    char unk098[0xA0 - 0x98];         // +0x098 (flags)
    Math::Vector4f stagePosition;     // +0x0A0 (SetStage 0x007CDC55 movaps)
    Quaternion stageOrientation;      // +0x0B0 (SetStage 0x007CDC5E..)
    char unk0C0[0xE8 - 0xC0];         // +0x0C0 (stage resource, end script)
    int speakingLines;                // +0x0E8
    ECBase::ECDynArray<BindRecord> bindRecords;  // +0x0EC (its s_default 0x00C117B8)
    char usedObjectIds[0x10];         // +0x0FC vector of object ids (type not settled)
    char unk10C[0x118 - 0x10C];       // +0x10C (holdAtEnd, yieldWhileBinding, warmUp)
    unsigned char field_0x118;        // +0x118
    bool playedThrough;               // +0x119 (Skip 0x007CD110 sets it, Start 0x007CD0E1 clears it)
    char unk11A[0x11E - 0x11A];       // +0x11A (showLoadingScene, animSoundEvents, playUntilVoCompletes, ...)
    unsigned char field_0x11e;        // +0x11E
    char unk11F[0x15C - 0x11F];       // +0x11F (stage speaker, animatic, blend tree)
    std::wstring blendtreeName;       // +0x15C (Load 0x007E1BEA: Left(blendtree, length - 4))
    char unk178[0x190 - 0x178];       // +0x178 (henchman counter, turn offset)
    ECBase::ECDynArray<float> skipMarkers;  // +0x190 (ActionSkipMarker::ActionSkipMarker 0x007DCCCD adds its start time)
    char unk1A0[0x1B4 - 0x1A0];       // +0x1A0 (sound projects, jump target)
    bool skipped;                     // +0x1B4
    char unk1B5[0x1C8 - 0x1B5];       // +0x1B5 (preloads)
    ECBase::ECDynArray<EC::Cutscene::Actor*> actors;  // +0x1C8 (AddActor 0x007E0D84 push_back)
    EC::Cutscene::Actor* cameraActor;  // +0x1D8
    char unk1DC[0x22C - 0x1DC];       // +0x1DC (LOD curves, origin, henchman tag)
    EC::Cutscene::Actor* henchmanActor;  // +0x22C (BindObjectToActor 0x007E31C9)
    unsigned int* henchmanActions;    // +0x230 the henchman action list (three words, Load 0x007E2032..0x007E2042)
    Gff4::Block* henchmanActions1;    // +0x234
    unsigned int henchmanActions2;    // +0x238
    Conversation* conversation;       // +0x23C (Conversation::MakeLineCutscene 0x007F0B0D)
    char unk240[0x250 - 0x240];       // +0x240 (line id, owner id)
};
typedef char CutscenePlayer_size_check[sizeof(CutscenePlayer) == 0x250 ? 1 : -1];
