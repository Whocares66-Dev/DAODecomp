#include <intrin.h>
#include "OC3Ent/Face/FxClass.h"
#include <new>
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{

extern const double DAT_00B57368;

extern FxClass *DAT_00C4BD54;
extern FxClass *DAT_00C4BDA4;
FxClass *FUN_00A12DC0();

void ConstructAtFxAnimCurve(FxAnimCurve *curve);

template <class T> static __forceinline void SerializeCurve(T *element, FxArchive &archive)
{
    element->Serialize(archive);
}

template <> __forceinline FxArray<FxAnimCurve>::FxArray(unsigned int length) : FxArrayStorage<FxAnimCurve>(length)
{
}

template <> inline FxArray<FxAnimCurve>::~FxArray();
template <> void FxArray<FxAnimCurve>::Clear();

FxArrayStorage<FxAnimCurve>::~FxArrayStorage()
{
    FxAnimCurve *end = data + count;
    for (FxAnimCurve *element = data; element != end; ++element)
        if (element)
            element->~FxAnimCurve();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0C7E0
void FxAnim::FUN_00A0C7E0()
{
    unk18 = 3.4028234663852886e+38f;
    unk1C = 1.1754943508222875e-38f;
    float low = 0.0f, high = 0.0f;
    unsigned count = curves.count;

    for (unsigned i = 0; i < count; ++i)
    {
        curves.data[i].GetRange(&low, &high);
        float a = low < unk18 ? low : unk18;
        unk18 = a;
        float b = high > unk1C ? high : unk1C;
        unk1C = b;
    }
    if (unk18 == 3.4028234663852886e+38 && unk1C == DAT_00B57368)
    {
        unk18 = 0.0f;
        unk1C = 1.0f;
    }
}

// FUNCTION: 0x00A0CA90
template <> FxArchive &FxArray<FxAnimCurve>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        unsigned int version = 0;
        arc.FUN_00A0E2E0(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.FUN_00A0E350(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeCurve(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxAnimCurve *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxAnimCurve(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxAnimCurve *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        FxSwap(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
}

template <> inline FxArray<FxAnimCurve>::~FxArray()
{
}

// FUNCTION: 0x00A0D0F0
FxAnim::~FxAnim()
{
}

// FUNCTION: 0x00A0D270
FxAnim::FxAnim() : unk18(0.0f), unk1C(1.0f), unk20(0.16f), unk24(0.22f), unk4C(-1), unk50(0)
{
}

// FUNCTION: 0x00A0D310 OC3Ent::Face::FxAnim::`scalar deleting destructor'

// FUNCTION: 0x00A0D7C0
void ConstructAtFxAnim(FxAnim *object)
{
    new (object) FxAnim;
}

// FUNCTION: 0x00A0D810
FxObject *FUN_00A0D810()
{
    return new FxAnim;
}

// FUNCTION: 0x00A0D880
FxClass *FUN_00A0D880()
{
    return new FxClass("FxAnim", 6, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = FUN_00A12DC0()), sizeof(FxAnim),
                       FUN_00A0D810);
}

// FUNCTION: 0x00A0DB10
FxClass *FxAnim::vf00()
{
    FxClass *type = DAT_00C4BD54;
    if (!type)
        DAT_00C4BD54 = type = FUN_00A0D880();
    return type;
}

// FUNCTION: 0x00A0DB30
void FxAnim::vf04()
{
    FxClass *type = DAT_00C4BD54;
    if (!type)
        DAT_00C4BD54 = type = FUN_00A0D880();
    type->GetCurrentVersion();
}

// Folded with the user-property array cleanup at 0x00A140E0.
template <> void FxArray<FxAnimCurve>::Clear()
{
    FxAnimCurve *end = data + count;
    for (FxAnimCurve *curve = data; curve != end; ++curve)
    {
        if (curve)
            curve->~FxAnimCurve();
    }
    FxFree(data, capacity * sizeof(FxAnimCurve));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0C9E0
template <> FxArray<FxAnimCurve>::FxArray(const FxArray &other) : FxArrayStorage<FxAnimCurve>(&other)
{
    while (count < other.count)
    {
        const FxAnimCurve *source = other.data + count;
        FxAnimCurve *destination = data + count;
        ::new (destination) FxAnimCurve(*source);
        ++count;
    }
}

} // namespace Face
} // namespace OC3Ent
