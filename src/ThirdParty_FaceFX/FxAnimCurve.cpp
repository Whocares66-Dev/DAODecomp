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

static inline FxAnimCurve::Key &BackKey(FxArray<FxAnimCurve::Key> &arr)
{
    return arr.data[arr.count - 1];
}

// Evaluates a keyed curve at a given time.
// FUNCTION: 0x00A16890
float FxAnimCurve::EvaluateAt(float time)
{
    float result = 0.0f;
    unsigned num = keys.count;
    if (num > 0)
    {
        Key *k = keys.data;
        if (time <= k[0].GetTime())
            result = k[0].value;
        else if (time >= BackKey(keys).GetTime())
            result = BackKey(keys).value;
        else if (num == 1)
            result = k[0].value;
        else
        {
            // Reload the search state after constructing the scratch keys.
            _ReadWriteBarrier();
            Key a, b;
            unsigned cached = cachedKeyIndex;
            unsigned numKeys = keys.count;
            unsigned i = 0;
            unsigned end = numKeys - 1;
            if (cached != -1 && keys.data[cached].GetTime() <= time)
                i = cached;
            for (; i < end; ++i)
            {
                if (keys.data[i].GetTime() <= time && time < keys.data[i + 1].GetTime())
                    break;
            }
            if (i != end)
            {
                a = keys.data[i];
                b = keys.data[i + 1];
            }
            else
            {
                a = keys.data[i - 1];
                b = keys.data[i];
            }
            cachedKeyIndex = i;
            if (interpolationType == 0)
            {
                float dt = b.time - a.time;
                float t = (time - a.time) / dt;
                float m0 = a.outSlope * dt, m1 = b.inSlope * dt;
                result = t * (t * (t * ((a.value * 2.0 - b.value * 2.0) + m0 + m1) +
                                   ((b.value * 3.0 - a.value * 3.0) - m0 * 2.0 - m1)) +
                              m0) +
                         a.value;
            }
            else if (interpolationType == 1)
            {
                float dt = b.time - a.time;
                float t = (time - a.time) / dt;
                result = t * (b.value - a.value) + a.value;
            }
        }
    }
    return result;
}

// FUNCTION: 0x00A16BF0
void FxAnimCurve::GetRange(float *minimum, float *maximum)
{
    *minimum = 3.402823466e+38f;
    *maximum = 1.175494351e-38f;
    if (keys.count <= 0)
    {
    }
    else
    {
        *maximum = keys.data[keys.count - 1].time;
        *minimum = keys.data[0].time;
    }
    if (3.4028234663852886e+38 == *minimum && 1.1754943508222875e-38 == *maximum)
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

// FUNCTION: 0x00A16CB0
template <> FxArray<FxAnimCurve::Key>::FxArray(const FxArray &other) : FxArrayStorage<FxAnimCurve::Key>(&other)
{
    while (count < other.count)
    {
        const FxAnimCurve::Key &source = other.data[count];
        FxAnimCurve::Key *destination = &data[count];
        new (destination) FxAnimCurve::Key(source);
        ++count;
    }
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

// Rebuilds the curve keys from groups of four serialized floats.
// FUNCTION: 0x00A16FB0
void FxAnimCurve::InsertKeys(float *values, unsigned keyCount)
{
    if (values && keyCount > 0)
    {
        FxArray<Key> temporary(keyCount);
        temporary.count = keyCount;
        // Preserve the initial range check after setting the array length.
        unsigned index = keyCount ^ temporary.count;
        if (keyCount > index)
            do
            {
                float time = *values++;
                float value = *values++;
                float inSlope = *values++;
                float outSlope = *values++;
                new (&temporary.data[index]) Key(time, value, inSlope, outSlope);
            } while (++index < keyCount);
        FxSwap(keys.data, temporary.data);
        FxSwap(keys.capacity, temporary.capacity);
        unsigned oldCount = keys.count;
        keys.count = keyCount;
        temporary.count = oldCount;
        static_cast<volatile unsigned &>(cachedKeyIndex) = -1;
    }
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

} // namespace Face
} // namespace OC3Ent
