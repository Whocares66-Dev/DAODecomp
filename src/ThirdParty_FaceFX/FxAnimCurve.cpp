#include "PCH/FaceFXPCH.h"
#include <intrin.h>
#include <new>
#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

FxArchive &FUN_00A1C620(FxArchive &arc, float *values);

template <class T> static __forceinline void SwapStorage(T *&left, T *&right)
{
    T *saved = left;
    _WriteBarrier();
    left = right;
    _WriteBarrier();
    right = saved;
}

extern const float DAT_00AF0D18, DAT_00B35794;
extern const double DAT_00B0EC48, DAT_00B57368;

extern FxClass *g_fxNamedObjectClass;
FxObject *FUN_00A171C0();

FxClass *g_fxAnimCurveClass;

// FUNCTION: 0x00A16800
template <> FxArray<FxAnimCurve::Key>::FxArray(unsigned length) : FxArrayStorage<FxAnimCurve::Key>(length)
{
}

// FUNCTION: 0x00A16840
void FUN_00A16840(FxAnimCurve::Key *p)
{
    new (p) FxAnimCurve::Key;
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
template <> __declspec(noinline) FxArrayStorage<FxAnimCurve::Key>::~FxArrayStorage()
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
        arc.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    unsigned int length = count;
    arc.operator<<(length);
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
    : FxNamedObject(other), FxDataContainer(other), keys(other.keys), cachedKeyIndex(-1),
      interpolationType(other.interpolationType)
{
}

// FUNCTION: 0x00A16F50
FxAnimCurve::~FxAnimCurve()
{
}

// FUNCTION: 0x00A170D0
FxAnimCurve::FxAnimCurve() : cachedKeyIndex(-1), interpolationType(0)
{
}

// FUNCTION: 0x00A17140 OC3Ent::Face::FxAnimCurve::`scalar deleting destructor'

// FUNCTION: 0x00A17160
void FxAnimCurve::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    unsigned short version = arc.SerializeClassVersion("FxAnimCurve", 0, 0);
    unsigned int mode = interpolationType;
    arc.operator<<(mode);
    interpolationType = mode;
    if (arc.IsLoading() && version < 1)
        keys.Serialize(arc);
}

// FUNCTION: 0x00A171C0
FxObject *FUN_00A171C0()
{
    return new FxAnimCurve;
}

// FUNCTION: 0x00A17230
FxClass *FxAnimCurve::ConstructClassDesc()
{
    return new FxClass("FxAnimCurve", 1,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxAnimCurve), FUN_00A171C0);
}

// FUNCTION: 0x00A172C0
FxClass *FxAnimCurve::vf00()
{
    FxClass *type = g_fxAnimCurveClass;
    if (!type)
        g_fxAnimCurveClass = type = FxAnimCurve::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A172E0
void FxAnimCurve::vf04()
{
    FxClass *type = g_fxAnimCurveClass;
    if (!type)
        g_fxAnimCurveClass = type = FxAnimCurve::ConstructClassDesc();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A1C590
FxAnimCurve::Key::Key(float position, float v, float in, float out)
{
    time = position;
    userData = 0;
    value = v;
    inSlope = in;
    outSlope = out;
}

// FUNCTION: 0x00A1C5C0
FxAnimCurve::Key::Key(const Key &other)
    : time(other.time), value(other.value), inSlope(other.inSlope), outSlope(other.outSlope), userData(other.userData)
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
        userData = other.userData;
    }
    return *this;
}

} // namespace Face
} // namespace OC3Ent
