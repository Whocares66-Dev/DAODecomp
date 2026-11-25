#pragma once
// EC::Cutscene::Actor::ActionShake: 0x54 bytes (the allocation at 0x007DDBC2 pushes 0x54 before the constructor
// 0x007DA990). Base Action (RTTI; constructor 0x007DA530). Vftable 0x00B23218, 9 slots: the scalar deleting
// destructor 0x007DAC80 and Update 0x007D0ED0; the other slots are shared stubs.
#include "ECBase/ECDynArray.h"
#include "EC/Cutscene/Actor/Action.h"

namespace EC { namespace Cutscene {
class Actor::ActionShake : public Actor::Action {
public:
    ActionShake(Gff4::StructReader* reader, Actor* actor);  // 0x007DA990
    virtual ~ActionShake();  // 0x007D9270
    virtual void Update(float dt, float tLocal);  // 0x007D0ED0

    // members from the constructor's StructReader reads (ReadByte 0x004EBFC0, ReadDword 0x004E4300, ReadFloat 0x004EBF70)
    unsigned char field_0x28;  // +0x28: ReadByte, field 0x15E0 (read by Update 0x007D0EFC)
    char pad_0029[3];
    int field_0x2C;  // +0x2C: ReadDword, field 0x15E3
    float field_0x30;  // +0x30: ReadFloat, field 0x15E4
    unsigned char field_0x34;  // +0x34: ReadByte, field 0x15E5
    unsigned char field_0x35;  // +0x35: ReadByte != 0, field 0x15E6
    char pad_0036[2];
    float field_0x38;  // +0x38: ReadFloat, field 0x15E7
    float field_0x3C;  // +0x3C: ReadFloat, field 0x15E8
    float field_0x40;  // +0x40: ReadFloat, field 0x15E9
    ECBase::ECDynArray<float> field_0x44;  // +0x44: ctor 0x005D27A0, floats read at [first + n*4] by Update
};
} }
typedef char EC__Cutscene__ActionShake_size[sizeof(EC::Cutscene::Actor::ActionShake) == 0x54 ? 1 : -1];
