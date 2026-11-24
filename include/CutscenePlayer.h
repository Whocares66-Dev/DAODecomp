#pragma once
#include "ECBase/ECDynArray.h"

namespace ECBase { class ECString; }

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

    char unk000[0x94];                // +0x000 (area, fps, clock, view, ... see structs.csv)
    int state;                        // +0x094: 2 in the constructor, 0 after Load, 6 when Load fails
    char unk098[0xE8 - 0x98];         // +0x098 (flags, stage, end script, ... see structs.csv)
    int speakingLines;                // +0x0E8
    ECBase::ECDynArray<BindRecord> bindRecords;  // +0x0EC (its s_default 0x00C117B8)
    char usedObjectIds[0x10];         // +0x0FC vector of object ids (type not settled)
    char unk10C[0x250 - 0x10C];       // +0x10C
};
