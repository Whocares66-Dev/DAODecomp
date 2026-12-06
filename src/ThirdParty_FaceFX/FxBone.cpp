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

void ConstructAtFxBone(FxBone *);

// FUNCTION: 0x00A14C00
template <> FxArray<FxBone>::~FxArray()
{
}

static inline void SerializeBone(FxBone *element, FxArchive &arc)
{
    element->Serialize(arc);
}

static inline void SwapBoneUint(unsigned int &a, unsigned int &b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// FUNCTION: 0x00A14C60
template <> FxArchive &FxArray<FxBone>::Serialize(FxArchive &arc)
{
    if (arc.GetArchiveVersion() < 1700 && arc.IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        arc.operator<<(version.value);
    }
    unsigned int length = count;
    arc.operator<<(length);
    bool saving = arc.mode == 4 || arc.mode == 2 || arc.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            SerializeBone(data + i, arc);
    }
    if (!saving)
    {
        FxArray pending(length);
        if (length > 0)
        {
            FxBone *item = pending.data;
            unsigned int i = 0;
            do
            {
                ConstructAtFxBone(item);
                item->Serialize(arc);
                ++i;
                ++item;
            } while (i < length);
        }
        FxBone *oldData = data;
        _WriteBarrier();
        data = pending.data;
        _WriteBarrier();
        pending.data = oldData;
        SwapBoneUint(capacity, pending.capacity);
        unsigned int oldCount = count;
        count = length;
        pending.count = oldCount;
    }
    return arc;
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

#pragma inline_depth()

} // namespace Face
} // namespace OC3Ent
