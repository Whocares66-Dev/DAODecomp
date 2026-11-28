#pragma once
// EC::Cutscene::Actor::ActionShake: 0x54 bytes (the allocation at 0x007DDBC2
// pushes 0x54 before the constructor 0x007DA990). Base Action (RTTI;
// constructor 0x007DA530). Vftable 0x00B23218, 9 slots: the scalar deleting
// destructor 0x007DAC80 and Update 0x007D0ED0; the other slots are shared
// stubs.
#include "ECBase/ECDynArray.h"
#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionShake : public Actor::Action
{
  public:
    ActionShake(Gff4::StructReader *reader, Actor *actor); // 0x007DA990
    virtual ~ActionShake();                                // 0x007D9270
    virtual void Update(float dt, float tLocal);           // 0x007D0ED0

    // members from the constructor's StructReader reads (ReadByte 0x004EBFC0,
    // ReadDword 0x004E4300, ReadFloat 0x004EBF70)
    unsigned char shakeType; // +0x28: ReadByte, field 0x15E0 (read by Update 0x007D0EFC)
    char pad_0029[3];
    int noiseSeed;           // +0x2C: ReadDword, field 0x15E3
    float noiseFrequency;    // +0x30: ReadFloat, field 0x15E4
    unsigned char noiseType; // +0x34: ReadByte, field 0x15E5
    bool noiseCorrelated;    // +0x35: ReadByte != 0, field 0x15E6
    char pad_0036[2];
    float noiseRoughness;                    // +0x38: ReadFloat, field 0x15E7
    float rampIn;                            // +0x3C: ReadFloat, field 0x15E8
    float rampOut;                           // +0x40: ReadFloat, field 0x15E9
    ECBase::ECDynArray<float *> noiseTables; // +0x44: ctor 0x005D27A0, float* tables read by Update
    __forceinline float **CurveTable(unsigned int i)
    {
        if (i < noiseTables.size())
            return &noiseTables.RawFirst()[i];
        return &ECBase::ECDynArray<float *>::s_default;
    }
};
} // namespace Cutscene
} // namespace EC
typedef char EC__Cutscene__ActionShake_size[sizeof(EC::Cutscene::Actor::ActionShake) == 0x54 ? 1 : -1];
