#pragma once

#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxBone.h"

namespace OC3Ent
{
namespace Face
{

class FxCompiledFaceGraph;
class FxFaceGraph;

struct FxMasterBonePose
{
    __forceinline FxMasterBonePose() : index(~0u)
    {
    }

    explicit __forceinline FxMasterBonePose(const FxMasterBonePose *other) : index(other->index), bone(&other->bone)
    {
    }

    __forceinline FxMasterBonePose(unsigned int nodeIndex, const FxName &name, const float *translation,
                                   const float *rotation, const float *scale)
        : index(nodeIndex), bone(name, translation, rotation, scale)
    {
    }

    unsigned int index;
    FxBone bone;
};

// Pose arrays use the same storage cleanup on normal exit and constructor unwinding.
template <> struct FxArrayStorage<FxMasterBonePose> : public FxArrayFields<FxMasterBonePose>
{
    __forceinline FxArrayStorage()
    {
    }

    explicit __forceinline FxArrayStorage(unsigned length)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<FxMasterBonePose *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }

    explicit __forceinline FxArrayStorage(const FxArrayFields<FxMasterBonePose> *source)
    {
        unsigned length = source->count;
        FxMasterBonePose *storage;
        if (length == 0)
            storage = 0;
        else
            storage = static_cast<FxMasterBonePose *>(FxAlloc(length * sizeof(*data)));
        data = storage;
        capacity = length;
        count = 0;
    }

    enum StoreMode
    {
        storeImmediately
    };

    __forceinline FxArrayStorage(unsigned length, StoreMode)
    {
        if (!length)
            static_cast<FxMasterBonePose *volatile &>(data) = 0;
        else
            static_cast<FxMasterBonePose *volatile &>(data) =
                static_cast<FxMasterBonePose *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }

    __forceinline FxArrayStorage(unsigned n, unsigned &savedCapacity, unsigned emptyCapacity)
    {
        const unsigned reserved = n ? n : emptyCapacity;
        savedCapacity = reserved;
        if (!n)
            static_cast<FxMasterBonePose *volatile &>(data) = 0;
        else
            static_cast<FxMasterBonePose *volatile &>(data) =
                static_cast<FxMasterBonePose *>(FxAlloc(n * sizeof(*data)));
        capacity = reserved;
        count = 0;
    }

    ~FxArrayStorage(); // 0x00A187A0
};

template <> __forceinline FxArray<FxMasterBonePose>::FxArray(unsigned length) : FxArrayStorage<FxMasterBonePose>(length)
{
}

template <> __forceinline FxArray<FxMasterBonePose>::~FxArray()
{
}

void FUN_00A186E0(FxMasterBonePose *storage);
void ConstructMasterBonePose(FxMasterBonePose *destination, const FxMasterBonePose *source);

struct FxMasterBoneRotation
{
    float w, x, y, z;
    __forceinline FxMasterBoneRotation() : w(1), x(0), y(0), z(0)
    {
    }
    __forceinline FxMasterBoneRotation(float w, float x, float y, float z) : w(w), x(x), y(y), z(z)
    {
    }
    static __forceinline FxMasterBoneRotation Inverse(const float *q)
    {
        return FxMasterBoneRotation(q[0], -q[1], -q[2], -q[3]);
    }
};

struct FxMasterBoneListEntry
{
    ~FxMasterBoneListEntry();                                  // 0x00A18E00
    FxMasterBoneListEntry();                                   // 0x00A18EF0
    explicit FxMasterBoneListEntry(const FxBone &bone);        // 0x00A18D60
    FxMasterBoneListEntry(const FxMasterBoneListEntry &other); // 0x00A18E60
    void FUN_00A18F60(FxFaceGraph *graph,
                      FxCompiledFaceGraph *compiled); // 0x00A18F60

    FxBone bone;
    FxMasterBoneRotation inverseRotation;
    unsigned int index;
    float defaultWeight;
    float weight;
    FxArray<FxMasterBonePose> poses;
};

void DestroyMasterBoneEntries(FxMasterBoneListEntry *first, FxMasterBoneListEntry *end);

template <> __forceinline FxArray<FxMasterBoneListEntry>::~FxArray()
{
    DestroyMasterBoneEntries(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

typedef char FxMasterBoneListEntry_size[sizeof(FxMasterBoneListEntry) == 0x58 ? 1 : -1];

} // namespace Face
} // namespace OC3Ent
