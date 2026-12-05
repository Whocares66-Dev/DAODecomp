#include "PCH/FaceFXPCH.h"
#include <intrin.h>
#include <new>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxMasterBoneListEntry.h"

namespace OC3Ent
{
namespace Face
{
extern FxClass *g_fxNamedObjectClass;

FxObject *FUN_00A149D0();

FxClass *g_fxBoneClass;

// FUNCTION: 0x00A148D0
inline FxBone::FxBone() : position(0.0f, 0.0f, 0.0f), scale(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x00A14910
FxBone::FxBone(const FxName &name, const FxVec3 &position, const FxQuat &rotation, const FxVec3 &scale)
    : FxNamedObject(name), position(position), rotation(rotation), scale(scale)
{
}

// FUNCTION: 0x00A14970
FxBone::~FxBone()
{
}

// FUNCTION: 0x00A14980
void FxBone::Serialize(FxArchive &arc)
{
    FxNamedObject::Serialize(arc);
    arc.SerializeClassVersion("FxBone", 0, 0);
    arc << position << rotation << scale;
}

// Allocates and initializes a bone.
// FUNCTION: 0x00A149D0
FxObject *FUN_00A149D0()
{
    return new FxBone;
}

// FUNCTION: 0x00A14A50
FxClass *FxBone::ConstructClassDesc()
{
    return new FxClass("FxBone", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxBone), FUN_00A149D0);
}

// FUNCTION: 0x00A14AE0 OC3Ent::Face::FxBone::`scalar deleting destructor'

// FUNCTION: 0x00A14B10
FxClass *FxBone::vf00()
{
    FxClass *type = g_fxBoneClass;
    if (!type)
        g_fxBoneClass = type = FxBone::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A14B30
void FxBone::vf04()
{
    FxClass *type = g_fxBoneClass;
    if (!type)
        g_fxBoneClass = type = FxBone::ConstructClassDesc();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A14B50
FxBone::FxBone(const FxBone &other)
    : FxNamedObject(other), position(other.position), rotation(other.rotation), scale(other.scale)
{
}

// Placed here so the only TU emitting FxBone::vftable and FxBone's scalar deleting
// destructor COMDAT (0x00A14AE0) sees inline FxBone::~FxBone().
// FUNCTION: 0x00A14DC0
template <> FxArray<FxBone>::FxArray(const FxArray &other) : FxArrayStorage<FxBone>(&other)
{
    while (count < other.count)
    {
        const FxBone *source = other.data + count;
        FxBone *destination = data + count;
        ::new (destination) FxBone(source);
        ++count;
    }
}

#pragma inline_depth(0)
template <> void FxArray<FxMasterBonePose>::Reserve(unsigned n);

// FUNCTION: 0x00A187A0
FxArrayStorage<FxMasterBonePose>::~FxArrayStorage()
{
    FxMasterBonePose *end = data + count;
    for (FxMasterBonePose *pose = data; pose != end; ++pose)
        if (pose)
            pose->bone.FxBone::~FxBone();
    FxFree(data, capacity * sizeof(FxMasterBonePose));
    data = 0;
    count = 0;
    capacity = 0;
}

#pragma inline_depth()
// FUNCTION: 0x00A187F0
template <> void FxArray<FxMasterBonePose>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArrayStorage<FxMasterBonePose> temp(n, FxArrayStorage<FxMasterBonePose>::storeImmediately);
        unsigned i = temp.count;
        while (i < count)
        {
            const FxMasterBonePose *source = data + i;
            FxMasterBonePose *dest = temp.data + i;
            new (dest) FxMasterBonePose(source);
            temp.count = i + 1;
            i = temp.count;
        }

        FxMasterBonePose *oldData = data;
        data = temp.data;
        temp.data = oldData;
        _ReadWriteBarrier();
        unsigned oldCapacity = capacity;
        static_cast<volatile unsigned &>(capacity) = n;
        static_cast<volatile unsigned &>(temp.capacity) = oldCapacity;
        unsigned oldSize = count;
        count = i;
        temp.count = oldSize;
    }
}

// Appends a bone pose, growing and copying the backing storage when full.
// FUNCTION: 0x00A18930
template <> void FxArray<FxMasterBonePose>::PushBack(const FxMasterBonePose &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArrayStorage<FxMasterBonePose> replacement(newCapacity);
        while (replacement.count < count)
        {
            const FxMasterBonePose *source = data + replacement.count;
            FxMasterBonePose *destination = replacement.data + replacement.count;
            new (destination) FxMasterBonePose(source);
            ++replacement.count;
        }
        ConstructMasterBonePose(replacement.data + replacement.count, &value);
        ++replacement.count;
        FxSwap(data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        FxSwap(count, replacement.count);
    }
    else
    {
        ConstructMasterBonePose(data + count, &value);
        ++count;
    }
}

// Copies an array of bone poses.
// FUNCTION: 0x00A18C50
template <> FxArray<FxMasterBonePose>::FxArray(const FxArray &other) : FxArrayStorage<FxMasterBonePose>(&other)
{
    while (count < other.count)
    {
        const FxMasterBonePose *source = other.data + count;
        FxMasterBonePose *destination = data + count;
        new (destination) FxMasterBonePose(source);
        ++count;
    }
}

// FUNCTION: 0x00A1C510
FxArchive &operator<<(FxArchive &arc, FxQuat &quat)
{
    return arc.operator<<(quat.w).operator<<(quat.x).operator<<(quat.y).operator<<(quat.z);
}

// FUNCTION: 0x00A1C540
FxArchive &operator<<(FxArchive &arc, FxVec3 &vector)
{
    return arc.operator<<(vector.x).operator<<(vector.y).operator<<(vector.z);
}

} // namespace Face
} // namespace OC3Ent
