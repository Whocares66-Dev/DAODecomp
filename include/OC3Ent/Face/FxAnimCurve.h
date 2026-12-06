#pragma once
#include "OC3Ent/Face/FxDataContainer.h"
#include "OC3Ent/Face/FxPlatform.h"
#include "OC3Ent/Face/FxArray.h"
// OC3Ent::Face::FxAnimCurve: 0x20 bytes. Base FxNamedObject (name at +4) (RTTI:
// FxNamedObject, FxObject, FxUseAllocator, FxDataContainer). FxAnim's +0xC
// array has a 0x20 stride. Size: the scalar deleting destructor 0x00A17140
// frees 0x20. Slots (vftable 0x00B579D8): 0 0x00A172C0, 1 0x00A172E0, 2
// 0x00A17140 (scalar deleting destructor), 3 0x00A17160. Members from the
// constructor 0x00A170D0 (FxNamedObject::FxNamedObject, 0x00451780 clears +8,
// then +0xC..+0x14 and +0x1C are zeroed) and the copy constructor 0x00A16ED0
// (copies +8, the +0xC array by 0x00A16CB0, and +0x1C; +0x18 is reset to -1).
// The +0xC array's 0x14-byte elements are destroyed by 0x005BDCF0 (not
// virtual).
#include "OC3Ent/Face/FxNamedObject.h"

namespace OC3Ent
{
namespace Face
{
class FxAnimCurve : public FxNamedObject, public FxDataContainer
{
  public:
    static FxClass *ConstructClassDesc();           // 0x00A17230
    float EvaluateAt(float time);                   // 0x00A16890
    void InsertKeys(float *values, unsigned count); // 0x00A16FB0
    void GetRange(float *minimum, float *maximum);  // 0x00A16BF0
    inline float GetStartTime() const
    {
        return keys.count > 0 ? keys.data[0].time : FxInvalidValue;
    }

    struct Key
    {
        float time, value, inSlope, outSlope;
        unsigned int userData;

        __forceinline float GetTime() const
        {
            return time;
        }

        Key(); // 0x00A1C570 folded with NXU::NxJointLimitSoftDesc::NxJointLimitSoftDesc
        Key(float time, float value, float inSlope, float outSlope); // 0x00A1C590
        Key(const Key &other);                                       // 0x00A1C5C0
        ~Key();                                                      // 0x005BDCF0
        Key &operator=(const Key &key);                              // 0x00A1C5F0
    };
    virtual void Serialize(FxArchive &arc); // 0x00A17160
    virtual FxClass *vf00();                // 0x00A172C0
    virtual void vf04();                    // 0x00A172E0
    FxAnimCurve();                          // 0x00A170D0
    FxAnimCurve(const FxAnimCurve &);       // 0x00A16ED0
    virtual ~FxAnimCurve();                 // body 0x00A16F50, deleting 0x00A17140

    FxArray<Key> keys;              // +0xC
    unsigned int cachedKeyIndex;    // +0x18 cached key index, reset to -1
    unsigned int interpolationType; // +0x1C 0 = cubic Hermite, 1 = linear
};

template <> FxArray<FxAnimCurve::Key>::FxArray(unsigned length);      // 0x00A16800
template <> FxArray<FxAnimCurve::Key>::FxArray(const FxArray &other); // 0x00A16CB0

template <> __forceinline FxArrayStorage<FxAnimCurve::Key>::FxArrayStorage(unsigned length)
{
    data = length == 0 ? 0 : static_cast<FxAnimCurve::Key *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <>
__forceinline FxArrayStorage<FxAnimCurve::Key>::FxArrayStorage(const FxArrayFields<FxAnimCurve::Key> *source)
{
    unsigned length = source->count;
    FxAnimCurve::Key *buffer;
    if (length == 0)
        buffer = 0;
    else
        buffer = static_cast<FxAnimCurve::Key *>(FxAlloc(length * sizeof(*data)));
    data = buffer;
    capacity = length;
    count = 0;
}

// The storage base releases partially constructed arrays during copy-constructor unwinding.
template <> __declspec(noinline) FxArrayStorage<FxAnimCurve::Key>::~FxArrayStorage(); // 0x00A16C50
template <> __forceinline FxArray<FxAnimCurve::Key>::~FxArray()
{
}

template <> struct FxArrayStorage<FxAnimCurve> : public FxArrayFields<FxAnimCurve>
{
    __forceinline FxArrayStorage()
    {
    }
    explicit __forceinline FxArrayStorage(unsigned length)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<FxAnimCurve *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }
    explicit __forceinline FxArrayStorage(const FxArrayFields<FxAnimCurve> *source)
    {
        unsigned length = source->count;
        FxAnimCurve *buffer;
        if (length == 0)
            buffer = 0;
        else
            buffer = static_cast<FxAnimCurve *>(FxAlloc(length * sizeof(*data)));
        data = buffer;
        capacity = length;
        count = 0;
    }
    ~FxArrayStorage();
};

} // namespace Face
} // namespace OC3Ent
