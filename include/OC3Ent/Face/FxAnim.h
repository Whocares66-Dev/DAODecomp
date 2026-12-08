#pragma once
// OC3Ent::Face::FxAnim: 0x54 bytes. Bases FxNamedObject (name at +4) and
// FxDataContainer (+8) (RTTI: FxNamedObject, FxObject, FxUseAllocator,
// FxDataContainer). FxAnimGroup's +8 array has a 0x54 stride. Size: the scalar
// deleting destructor 0x00A0D310 frees 0x54. Slots (vftable 0x00B57388): 0
// 0x00A0DB10, 1 0x00A0DB30, 2 0x00A0D310 (scalar deleting destructor), 3
// 0x00A0D330. Members from the constructor 0x00A0D270
// (FxNamedObject::FxNamedObject 0x00A12B60, FxDataContainer 0x00451780 on +8,
// then the rest zeroed but +0x18 0.0f, +0x1C 1.0f, +0x20 0.16f (0x00B573A8),
// +0x24 0.22f (0x00B573A4) and +0x4C -1) and the copy constructor 0x00A0D020:
//   +0xC an FxArray of 0x20-byte FxAnimCurve (copy 0x00A0C9E0, destructor
//   0x00A140E0), +0x28 an FxArray of 8-byte records (FxName + float; copy
//   0x00A0CD40, destructor 0x00A0CCF0), +0x34 and +0x40 FxStrings (copied by
//   0x00A08C90; the destructor 0x00A0D0F0 frees each (data, capacity) and
//   zeroes it, +0x40 first), +0x4C and +0x50 dwords.
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxDataContainer.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxAnimCurve.h"

namespace OC3Ent
{
namespace Face
{
struct FxAnimBoneWeight
{
    FxName name;
    float value;
};

template <> struct FxArrayStorage<FxAnimBoneWeight> : public FxArrayFields<FxAnimBoneWeight>
{
    __forceinline FxArrayStorage()
    {
    }
    explicit __forceinline FxArrayStorage(unsigned int n)
    {
        if (n == 0)
            data = 0;
        else
            data = static_cast<FxAnimBoneWeight *>(FxAlloc(n * sizeof(*data)));
        capacity = n;
        count = 0;
    }
    explicit __forceinline FxArrayStorage(const FxArrayFields<FxAnimBoneWeight> *source)
    {
        unsigned int n = source->count;
        FxAnimBoneWeight *p;
        if (n == 0)
            p = 0;
        else
            p = static_cast<FxAnimBoneWeight *>(FxAlloc(n * sizeof(*p)));
        data = p;
        capacity = n;
        count = 0;
    }
    ~FxArrayStorage();
};

// Out of line in its users (folded with FxArray<FxAnim::NamedValue>::Clear at 0x00A0CCF0).
inline __declspec(noinline) FxArrayStorage<FxAnimBoneWeight>::~FxArrayStorage()
{
    FxAnimBoneWeight *end = data + count;
    for (FxAnimBoneWeight *entry = data; entry != end; ++entry)
        if (entry)
            entry->name.FxName::~FxName();
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

class FxAnim : public FxNamedObject, public FxDataContainer
{
  public:
    typedef FxAnimBoneWeight NamedValue;

    void FindBounds();                      // 0x00A0C7E0
    FxAnim();                               // 0x00A0D270
    FxAnim(const FxAnim &);                 // 0x00A0D020
    virtual FxClass *vf00();                // 0x00A0DB10
    virtual void vf04();                    // 0x00A0DB30
    virtual ~FxAnim();                      // body 0x00A0D0F0, deleting 0x00A0D310
    virtual void Serialize(FxArchive &arc); // 0x00A0D330

    float GetEndTime() const
    {
        return endTime;
    }
    float GetDuration() const
    {
        return endTime - startTime;
    }

    FxArray<FxAnimCurve> curves;    // +0xC
    float startTime;                // +0x18 (0.0f)
    float endTime;                  // +0x1C (1.0f)
    float fadeInTime;               // +0x20 (0.16f)
    float fadeOutTime;              // +0x24 (0.22f)
    FxArray<NamedValue> values;     // +0x28
    FxString audioAssetPath;        // +0x34
    FxString audioAssetName;        // +0x40
    int audioAssetIndex;            // +0x4C (-1)
    unsigned int audioAssetPointer; // +0x50
};
template <> struct FxArrayStorage<FxAnim> : public FxArrayFields<FxAnim>
{
    __forceinline FxArrayStorage()
    {
    }
    explicit __forceinline FxArrayStorage(unsigned length)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<FxAnim *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }
    explicit __forceinline FxArrayStorage(const FxArrayFields<FxAnim> *source)
    {
        unsigned length = source->count;
        FxAnim *buffer;
        if (length == 0)
            buffer = 0;
        else
            buffer = static_cast<FxAnim *>(FxAlloc(length * sizeof(*data)));
        data = buffer;
        capacity = length;
        count = 0;
    }
    ~FxArrayStorage();
};

template <> __forceinline FxArray<FxAnim>::FxArray(unsigned int length) : FxArrayStorage<FxAnim>(length)
{
}

template <> inline FxArray<FxAnimBoneWeight>::~FxArray();

template <> inline FxArray<FxAnim>::~FxArray();

} // namespace Face
} // namespace OC3Ent

// Free functions defined in FxAnim.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
class FxClass;
} // namespace Face
} // namespace OC3Ent
namespace OC3Ent
{
namespace Face
{
class FxName;
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void ConstructAtFxName(FxName *);
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxClass * FUN_00A0D1A0();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
FxClass * FUN_00A0D880();
} // namespace Face
} // namespace OC3Ent
