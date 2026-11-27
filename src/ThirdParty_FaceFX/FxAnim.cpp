#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BD54;
extern FxClass* DAT_00C4BDA4;
FxClass* FUN_00A12DC0();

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
