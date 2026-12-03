#pragma once
// OC3Ent::Face::FxBone: 0x30 bytes. Base FxNamedObject (name at +4) (RTTI:
// FxNamedObject, FxObject, FxUseAllocator). Size: the scalar deleting
// destructor 0x00A14AE0 frees 0x30; FxBonePoseNode's +0x44 array has a 0x30
// stride. Slots (vftable 0x00B578F4): 0 0x00A14B10, 1 0x00A14B30, 2 0x00A14AE0
// (scalar deleting destructor), 3 0x00A14980 (takes one argument; hands the +8,
// +0x14 and +0x24 groups to three serializer calls 0x00A1C540/0x00A1C510).
// Members from the default constructor 0x00A148D0 (calls
// FxNamedObject::FxNamedObject 0x00A12B60) and the constructor 0x00A14910
// (name, position, rotation, scale): +8 FxVec3 position (0.0f), +0x14 FxQuat
// rotation (identity 1.0f, 0, 0, 0), +0x24 FxVec3 scale (0.0f).
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxQuat.h"
#include "OC3Ent/Face/FxVec3.h"

namespace OC3Ent
{
namespace Face
{
class FxBone : public FxNamedObject
{
  public:
    static FxClass *ConstructClassDesc(); // 0x00A14A50
    explicit __forceinline FxBone(const FxBone *source)
        : FxNamedObject(*source), position(source->position), rotation(source->rotation), scale(source->scale)
    {
    }
    FxBone(const FxName &name, const FxVec3 &position, const FxQuat &rotation,
           const FxVec3 &scale);            // 0x00A14910
    virtual void Serialize(FxArchive &arc); // 0x00A14980
    virtual FxClass *vf00();                // 0x00A14B10
    virtual void vf04();                    // 0x00A14B30
    FxBone(const FxBone &other);            // 0x00A14B50
    FxBone();                               // 0x00A148D0
    virtual inline ~FxBone();               // body 0x00A14970, deleting 0x00A14AE0

    FxVec3 position; // +0x8
    FxQuat rotation; // +0x14
    FxVec3 scale;    // +0x24
};

template <> struct FxArrayStorage<FxBone> : public FxArrayFields<FxBone>
{
    __forceinline FxArrayStorage()
    {
    }
    explicit __forceinline FxArrayStorage(unsigned length)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<FxBone *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }
    explicit __forceinline FxArrayStorage(const FxArrayFields<FxBone> *source)
    {
        unsigned length = source->count;
        FxBone *buffer;
        if (length == 0)
            buffer = 0;
        else
            buffer = static_cast<FxBone *>(FxAlloc(length * sizeof(*data)));
        data = buffer;
        capacity = length;
        count = 0;
    }
    __forceinline ~FxArrayStorage()
    {
        FxBone *end = data + count;
        for (FxBone *element = data; element != end; ++element)
            if (element)
                element->~FxBone();
        FxFree(data, capacity * sizeof(*data));
        data = 0;
        count = 0;
        capacity = 0;
    }
};

template <> __forceinline FxArray<FxBone>::FxArray(unsigned int length) : FxArrayStorage<FxBone>(length)
{
}

} // namespace Face
} // namespace OC3Ent
