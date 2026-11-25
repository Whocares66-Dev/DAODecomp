#pragma once
// OC3Ent::Face::FxAnim: 0x54 bytes. Base FxNamedObject (name at +4) (RTTI: FxNamedObject, FxObject, FxUseAllocator,
// FxDataContainer). FxAnimGroup's +8 array has a 0x54 stride.
// Size: the scalar deleting destructor 0x00A0D310 frees 0x54.
// Slots (vftable 0x00B57388): 0 0x00A0DB10, 1 0x00A0DB30, 2 0x00A0D310 (scalar deleting destructor), 3 0x00A0D330.
// Members from the constructor (the 0x00A0D29B region; 0x00451780 clears +8) and the copy constructor 0x00A0D020:
//   +8 an FxName, +0xC an FxArray of 0x20-byte FxAnimCurve (copy 0x00A0C9E0), +0x18 float 0.0f, +0x1C float 1.0f,
//   +0x20 float (constant 0.16f at 0x00B573A8), +0x24 float (constant 0.22f at 0x00B573A4),
//   +0x28 an FxArray of 8-byte records (FxName + float; destroy loop 0x00A0CCF0, copy 0x00A0CD40),
//   +0x34 and +0x40 12-byte byte arrays (FxString; copied by 0x00A08C90, freed as (data, capacity)),
//   +0x4C and +0x50 dwords (0, copied).
// Destructor body 0x00A0D0F0.
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxAnimCurve.h"

namespace OC3Ent {
namespace Face {
class FxAnim : public FxNamedObject {
public:
    struct NamedValue {
        char name[4];  // an FxName
        float value;
    };

    FxAnim(const FxAnim&);  // 0x00A0D020
    virtual ~FxAnim();  // body 0x00A0D0F0, deleting 0x00A0D310

    char name8[4];                   // +0x8 an FxName
    FxArray<FxAnimCurve> curves;     // +0xC
    float unk18;                     // +0x18 (0.0f)
    float unk1C;                     // +0x1C (1.0f)
    float unk20;                     // +0x20 (0.16f)
    float unk24;                     // +0x24 (0.22f)
    FxArray<NamedValue> values;      // +0x28
    FxString unk34;                  // +0x34
    FxString unk40;                  // +0x40
    unsigned int unk4C;              // +0x4C
    unsigned int unk50;              // +0x50
};
}
}
