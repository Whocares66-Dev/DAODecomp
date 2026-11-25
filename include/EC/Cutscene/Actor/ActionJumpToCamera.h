#pragma once
// EC::Cutscene::Actor::ActionJumpToCamera: a cutscene action that places the stage camera at a place.
// Base Actor::Action (RTTI). sizeof 0x80: the allocation before its constructor 0x007DC450 is `push 0x80`
// (exe_class.py alloc sizes {128: 1}).
// vftable 0x00B2346C (9 slots, through RTTI): 0 scalar deleting destructor 0x007DD0B0, 1 Update 0x007DF2F0 (its own);
// 2..8 are Action's (Stub::NoOp 0x005BDCF0, NoOp_4 0x00455850, ReturnFalse 0x005C5E80), not overridden.
// Members are those the constructor 0x007DC450 sets (the stores 0x007DC48C..0x007DC55D); gaps stay pad.
#include "EC/Cutscene/Actor/Action.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>

namespace EC { namespace Cutscene {
class Actor::ActionJumpToCamera : public Actor::Action {
public:
    ActionJumpToCamera(void* reader, void* actor);  // 0x007DC450
    virtual ~ActionJumpToCamera();  // slot 0, 0x007DD0B0 (scalar deleting), body 0x007DD050
    virtual void Update(float dt, float tLocal);  // slot 1, 0x007DF2F0
    void ApplyLookAtHeight(ECBase::ECString& primaryPlace, ECBase::ECDynArray<ECBase::ECString>& secondaryPlaces, int* lookingAtType);  // 0x007DE060
    void ApplyLookAtPitch();  // 0x007DE220 (parameters not read here)
    void PlaceStageCamera();  // 0x007DEAF0 (parameters not read here)

    ECBase::ECString name;  // +0x28: wstring constructor 0x004C0D90, assigned from GFF field 1 (0x007DC4ED)
    bool flag44;  // +0x44: GFF field 0x15C2 != 0 (0x007DC52C)
    bool flag45;  // +0x45: GFF field 0x15C3 != 0 (0x007DC55A)
    bool flag46;  // +0x46: cleared (0x007DC55D)
    char pad47[9];  // +0x47
    float f50;  // +0x50: 0.0 (0x007DC4A4)
    float f54;  // +0x54: 0.0
    float f58;  // +0x58: 0.0
    char pad5C[4];  // +0x5C
    float f60;  // +0x60: 0.0
    float f64;  // +0x64: 0.0
    float f68;  // +0x68: 0.0
    float f6C;  // +0x6C: 1.0 (fld1, 0x007DC4CC)
    float f70;  // +0x70: the constant 0x00ADEF18 (60.0, 0x007DC54C)
    char pad74[0xC];  // +0x74
};
} }
typedef char EC__Cutscene__ActionJumpToCamera_size[sizeof(EC::Cutscene::Actor::ActionJumpToCamera) == 0x80 ? 1 : -1];
typedef char EC__Cutscene__ActionJumpToCamera_off[offsetof(EC::Cutscene::Actor::ActionJumpToCamera, f70) == 0x70 ? 1 : -1];
