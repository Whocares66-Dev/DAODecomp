#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent {
namespace Face {

template<> FxArray<FxAnimCurve::Key>::~FxArray();

extern FxClass* DAT_00C4BDA4;
FxClass* CreateFxNamedObjectClass();
FxObject* FUN_00A171C0();

extern FxClass* DAT_00C4BDC8;
FxClass* CreateFxAnimCurveClass();

// FUNCTION: 0x00A16C50
template<> FxArray<FxAnimCurve::Key>::~FxArray()
{
    FxAnimCurve::Key* end = data + count;
    for (FxAnimCurve::Key* key = data; key != end; ++key) {
        if (key)
            key->~Key();
    }
    FxFree(data, capacity * sizeof(FxAnimCurve::Key));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A16ED0
FxAnimCurve::FxAnimCurve(const FxAnimCurve& other)
    : FxNamedObject(other), FxDataContainer(other), keys(other.keys), pad_0018(-1), unk1C(other.unk1C)
{
}

// FUNCTION: 0x00A16F50
FxAnimCurve::~FxAnimCurve()
{
}

// FUNCTION: 0x00A170D0
FxAnimCurve::FxAnimCurve() : pad_0018(-1), unk1C(0)
{
}

// FUNCTION: 0x00A17140 OC3Ent::Face::FxAnimCurve::`scalar deleting destructor'

// FUNCTION: 0x00A17160
void FxAnimCurve::Serialize(FxArchive& arc)
{
    FxNamedObject::Serialize(arc);
    unsigned short version = arc.FUN_00A0F520("FxAnimCurve", 0, 0);
    unsigned int mode = unk1C;
    arc.FUN_00A0E350(mode);
    unk1C = mode;
    if (arc.IsLoading() && version < 1)
        keys.Serialize(arc);
}

// FUNCTION: 0x00A171C0
FxObject* FUN_00A171C0()
{
    return new FxAnimCurve;
}

// FUNCTION: 0x00A17230
FxClass* CreateFxAnimCurveClass()
{
    return new FxClass("FxAnimCurve", 1,
        DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
        sizeof(FxAnimCurve), FUN_00A171C0);
}

}
}
