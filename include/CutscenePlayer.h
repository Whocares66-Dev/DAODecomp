#pragma once
#include "ECBase/ECDynArray.h"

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

    bool IsObjectBound(unsigned int objectId);  // 0x007D05B0

    char unk000[0xE8];                // +0x000 (area, fps, clock, view, stage, ... see structs.csv)
    int speakingLines;                // +0x0E8
    ECBase::ECDynArray<BindRecord> bindRecords;  // +0x0EC (its s_default 0x00C117B8)
    char usedObjectIds[0x10];         // +0x0FC vector of object ids (type not settled)
    char unk10C[0x250 - 0x10C];       // +0x10C
};
