#include "PCH/FaceFXPCH.h"
#include <intrin.h>
#include <new>
#include "OC3Ent/Face/FxAnimCurve.h"

namespace OC3Ent
{
namespace Face
{
template <> FxArray<FxAnimCurve::Key>::FxArray(const FxArray &other);

// Evaluates a keyed curve at a given time.
// FUNCTION: 0x00A16890
float FxAnimCurve::EvaluateAt(float time)
{
    float result = 0.0f;
    unsigned num = keys.Length();
    if (num > 0)
    {
        Key *k = keys.data;
        if (time <= k[0].GetTime())
            result = k[0].value;
        else if (time >= keys.Back().GetTime())
            result = keys.Back().value;
        else if (num == 1)
            result = k[0].value;
        else
        {
            // Reload the search state after constructing the scratch keys.
            _ReadWriteBarrier();
            Key a, b;
            unsigned cached = cachedKeyIndex;
            unsigned numKeys = keys.Length();
            unsigned i = 0;
            unsigned end = numKeys - 1;
            if (cached != -1 && keys[cached].GetTime() <= time)
                i = cached;
            for (; i < end; ++i)
            {
                if (keys[i].GetTime() <= time && time < keys[i + 1].GetTime())
                    break;
            }
            if (i != end)
            {
                a = keys[i];
                b = keys[i + 1];
            }
            else
            {
                a = keys[i - 1];
                b = keys[i];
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

// The executable shares this constructor body with NXU::NxJointLimitSoftDesc.
// FUNCTION: 0x00A1C570
FxAnimCurve::Key::Key()
{
    time = 0.0f;
    userData = 0;
    value = 0.0f;
    inSlope = 0.0f;
    outSlope = 0.0f;
}

} // namespace Face
} // namespace OC3Ent
