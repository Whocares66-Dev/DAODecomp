#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent {
namespace Face {

extern const double DAT_00B57368;

extern FxClass* DAT_00C4BD54;
extern FxClass* DAT_00C4BDA4;
FxClass* FUN_00A12DC0();

// FUNCTION: 0x00A0C7E0
void FxAnim::FUN_00A0C7E0()
{
    unk18 = 3.4028234663852886e+38f;
    unk1C = 1.1754943508222875e-38f;
    float low = 0.0f, high = 0.0f;
    unsigned count = curves.count;

    for (unsigned i = 0; i < count; ++i) {
        curves.data[i].GetRange(&low, &high);
        float a = low < unk18 ? low : unk18;
        unk18 = a;
        float b = high > unk1C ? high : unk1C;
        unk1C = b;
    }
    if (unk18 == 3.4028234663852886e+38 && unk1C == DAT_00B57368) {
        unk18 = 0.0f;
        unk1C = 1.0f;
    }
}

// FUNCTION: 0x00A0D0F0
FxAnim::~FxAnim()
{
}

// FUNCTION: 0x00A0D270
FxAnim::FxAnim()
    : unk18(0.0f), unk1C(1.0f), unk20(0.16f), unk24(0.22f), unk4C(-1), unk50(0)
{
}

// FUNCTION: 0x00A0D310 OC3Ent::Face::FxAnim::`scalar deleting destructor'

// FUNCTION: 0x00A0D7C0
void ConstructAtFxAnim(FxAnim* object)
{
    new (object) FxAnim;
}

// FUNCTION: 0x00A0D810
FxObject* FUN_00A0D810()
{
    return new FxAnim;
}

// FUNCTION: 0x00A0D880
FxClass* FUN_00A0D880()
{
    return new FxClass("FxAnim", 6, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = FUN_00A12DC0()),
                       sizeof(FxAnim), FUN_00A0D810);
}

// FUNCTION: 0x00A0DB10
FxClass* FxAnim::vf00()
{
    FxClass* type = DAT_00C4BD54;
    if (!type)
        DAT_00C4BD54 = type = FUN_00A0D880();
    return type;
}

// FUNCTION: 0x00A0DB30
void FxAnim::vf04()
{
    FxClass* type = DAT_00C4BD54;
    if (!type)
        DAT_00C4BD54 = type = FUN_00A0D880();
    type->GetCurrentVersion();
}

}
}
