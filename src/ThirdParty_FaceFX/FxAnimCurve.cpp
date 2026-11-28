#include <intrin.h>
#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

void FUN_00A16840(FxAnimCurve::Key *key);
FxArchive &FUN_00A1C620(FxArchive &arc, float *values);

template <class T> static __forceinline void SwapStorage(T *&left, T *&right)
{
    T *saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

template <> FxArray<FxAnimCurve::Key>::FxArray(unsigned int length);

extern const float DAT_00AF0D18, DAT_00B35794;
extern const double DAT_00B0EC48, DAT_00B57368;

template <> FxArray<FxAnimCurve::Key>::~FxArray();

extern FxClass *DAT_00C4BDA4;
FxClass *CreateFxNamedObjectClass();
FxObject *FUN_00A171C0();

extern FxClass *DAT_00C4BDC8;
FxClass *CreateFxAnimCurveClass();

// FUNCTION: 0x00A16800
template <> FxArray<FxAnimCurve::Key>::FxArray(unsigned length)
{
    data = length == 0 ? 0 : static_cast<FxAnimCurve::Key *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

// FUNCTION: 0x00A16BF0
void FxAnimCurve::GetRange(float *minimum, float *maximum)
{
    *minimum = DAT_00AF0D18;
    *maximum = DAT_00B35794;
    if (keys.count <= 0)
    {
    }
    else
    {
        *maximum = keys.data[keys.count - 1].time;
        *minimum = keys.data[0].time;
    }
    if (*minimum == DAT_00B0EC48 && *maximum == DAT_00B57368)
    {
        *minimum = 0.0f;
        *maximum = 0.0f;
    }
}

// FUNCTION: 0x00A16C50
template <> FxArray<FxAnimCurve::Key>::~FxArray()
{
    FxAnimCurve::Key *end = data + count;
    for (FxAnimCurve::Key *key = data; key != end; ++key)
    {
        if (key)
            key->~Key();
    }
    FxFree(data, capacity * sizeof(FxAnimCurve::Key));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A16D70
template <> FxArchive &FxArray<FxAnimCurve::Key>::Serialize(FxArchive &arc)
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
            FUN_00A1C620(arc, &data[i].time);
    }
    if (!saving)
    {
        FxArray temporary(length);
        if (length > 0)
        {
            FxAnimCurve::Key *current = temporary.data;
            unsigned int i = 0;
            do
            {
                FUN_00A16840(current);
                FUN_00A1C620(arc, &current->time);
                ++i;
                ++current;
            } while (i < length);
        }
        SwapStorage(data, temporary.data);
        FxSwap(capacity, temporary.capacity);
        unsigned int oldCount = count;
        count = length;
        temporary.count = oldCount;
    }
    return arc;
}

// FUNCTION: 0x00A16ED0
FxAnimCurve::FxAnimCurve(const FxAnimCurve &other)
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
void FxAnimCurve::Serialize(FxArchive &arc)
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
FxObject *FUN_00A171C0()
{
    return new FxAnimCurve;
}

// FUNCTION: 0x00A17230
FxClass *CreateFxAnimCurveClass()
{
    return new FxClass("FxAnimCurve", 1, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = CreateFxNamedObjectClass()),
                       sizeof(FxAnimCurve), FUN_00A171C0);
}

// FUNCTION: 0x00A172C0
FxClass *FxAnimCurve::vf00()
{
    FxClass *type = DAT_00C4BDC8;
    if (!type)
        DAT_00C4BDC8 = type = CreateFxAnimCurveClass();
    return type;
}

// FUNCTION: 0x00A172E0
void FxAnimCurve::vf04()
{
    FxClass *type = DAT_00C4BDC8;
    if (!type)
        DAT_00C4BDC8 = type = CreateFxAnimCurveClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A1C590
FxAnimCurve::Key::Key(float position, float v, float in, float out)
{
    time = position;
    unk10 = 0;
    value = v;
    inSlope = in;
    outSlope = out;
}

// FUNCTION: 0x00A1C5C0
FxAnimCurve::Key::Key(const Key &other)
    : time(other.time), value(other.value), inSlope(other.inSlope), outSlope(other.outSlope), unk10(other.unk10)
{
}

// FUNCTION: 0x00A1C5F0
FxAnimCurve::Key &FxAnimCurve::Key::operator=(const Key &other)
{
    if (this != &other)
    {
        time = other.time;
        value = other.value;
        inSlope = other.inSlope;
        outSlope = other.outSlope;
        unk10 = other.unk10;
    }
    return *this;
}

} // namespace Face
} // namespace OC3Ent
