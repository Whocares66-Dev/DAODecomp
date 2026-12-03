#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxRefObject.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *DAT_00C4BDA0;
FxClass *CreateFxObjectClass();
FxObject *CreateFxRefObject();

FxClass *DAT_00C4BDD4;
FxClass *CreateFxRefObjectClass();

// FUNCTION: 0x00A17C00
inline FxRefObject::FxRefObject() : unk4(0)
{
}

// FUNCTION: 0x00A17C20
inline FxRefObject::~FxRefObject()
{
}

// FUNCTION: 0x00A17C30
FxObject *CreateFxRefObject()
{
    return new FxRefObject;
}

// FUNCTION: 0x00A17CB0
FxClass *CreateFxRefObjectClass()
{
    return new FxClass("FxRefObject", 0, DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
                       sizeof(FxRefObject), CreateFxRefObject);
}

// FUNCTION: 0x00A17D40 OC3Ent::Face::FxRefObject::`scalar deleting destructor'

// FUNCTION: 0x00A17D70
FxClass *FxRefObject::vf00()
{
    FxClass *type = DAT_00C4BDD4;
    if (!type)
        DAT_00C4BDD4 = type = CreateFxRefObjectClass();
    return type;
}

// FUNCTION: 0x00A17D90
void FxRefObject::vf04()
{
    FxClass *type = DAT_00C4BDD4;
    if (!type)
        DAT_00C4BDD4 = type = CreateFxRefObjectClass();
    type->GetCurrentVersion();
}

// Slot 3: the exe shares this empty body with the other one-argument no-ops (0x00455850).
void FxRefObject::Serialize(FxArchive &)
{
}

} // namespace Face
} // namespace OC3Ent
