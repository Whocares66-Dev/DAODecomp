#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBonePoseNode.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxMasterBoneListEntry.h"
#include <new>

namespace OC3Ent
{
namespace Face
{

FxArchive &SerializeQuaternion(FxArchive &archive, float *values);

// FUNCTION: 0x00A186E0
void FUN_00A186E0(FxMasterBonePose *storage)
{
    new (storage) FxMasterBonePose;
}

// FUNCTION: 0x00A18740
void ConstructMasterBonePose(FxMasterBonePose *destination, const FxMasterBonePose *source)
{
    new (destination) FxMasterBonePose(*source);
}

// FUNCTION: 0x00A18D60
FxMasterBoneListEntry::FxMasterBoneListEntry(const FxBone &source)
    : bone(source), inverseRotation(FxMasterBoneRotation::Inverse(source.field14)), index(0x7fffffff),
      defaultWeight(1.0f), weight(1.0f), poses(0)
{
}

// FUNCTION: 0x00A18E00
inline FxMasterBoneListEntry::~FxMasterBoneListEntry()
{
}

// FUNCTION: 0x00A18E60
FxMasterBoneListEntry::FxMasterBoneListEntry(const FxMasterBoneListEntry &other)
    : bone(other.bone), inverseRotation(other.inverseRotation), index(other.index), defaultWeight(other.defaultWeight),
      weight(other.weight), poses(other.poses)
{
}

// FUNCTION: 0x00A18EF0
FxMasterBoneListEntry::FxMasterBoneListEntry()
    : inverseRotation(), index(0x7fffffff), defaultWeight(1.0f), weight(1.0f), poses(0)
{
}

extern FxClass *DAT_00C4BDB8;
extern FxClass *DAT_00C4BDB0;
FxClass *FUN_00A150F0();
FxClass *CreateFxFaceGraphNodeClass();

template <> void FxArray<FxMasterBonePose>::Reserve(unsigned int);
template <> void FxArray<FxMasterBonePose>::PushBack(const FxMasterBonePose &);

static __forceinline FxClass *BonePoseClass()
{
    if (!DAT_00C4BDB8)
        DAT_00C4BDB8 = FUN_00A150F0();
    return DAT_00C4BDB8;
}

static __forceinline FxClass *GraphNodeClass()
{
    if (!DAT_00C4BDB0)
        DAT_00C4BDB0 = CreateFxFaceGraphNodeClass();
    return DAT_00C4BDB0;
}

namespace
{
class BonePoseIterator
{
  public:
    BonePoseIterator(FxFaceGraphNode **node) : node(node)
    {
    }

    BonePoseIterator(const BonePoseIterator &other) : node(other.node)
    {
    }

    operator FxFaceGraphNode **() const
    {
        return node;
    }

    BonePoseIterator &operator++()
    {
        ++node;
        return *this;
    }

    FxFaceGraphNode *operator*() const
    {
        return *node;
    }

  private:
    FxFaceGraphNode **node;
};

struct BoneVectorDelta
{
    BoneVectorDelta(float x, float y, float z)
    {
        values[0] = x;
        values[1] = y;
        values[2] = z;
    }

    BoneVectorDelta(const BoneVectorDelta &other)
    {
        values[0] = other.values[0];
        values[1] = other.values[1];
        values[2] = other.values[2];
    }

    float values[3];
};
} // namespace

static __forceinline BoneVectorDelta SubtractBoneVectors(const float *value, const float *base)
{
    return BoneVectorDelta(value[0] - base[0], value[1] - base[1], value[2] - base[2]);
}

static __forceinline BonePoseIterator BeginBonePoses(FxFaceGraph *graph)
{
    FxClass *type = BonePoseClass();
    if (type != GraphNodeClass())
    {
        int index = graph->FUN_00A15690(type);
        if (index != -1)
            return graph->entries.data[index].nodes.data;
        return graph->nodes.data + graph->nodes.count;
    }
    return graph->nodes.data;
}

static __forceinline BonePoseIterator EndBonePoses(FxFaceGraph *graph)
{
    FxClass *type = BonePoseClass();
    if (type != GraphNodeClass())
    {
        int index = graph->FUN_00A15690(type);
        if (index != -1)
        {
            const FxArray<FxFaceGraphNode *> &nodes = graph->entries.data[index].nodes;
            return nodes.count + nodes.data;
        }
        return graph->nodes.data + graph->nodes.count;
    }
    return graph->nodes.data + graph->nodes.count;
}

static __forceinline bool PoseNameMatches(const FxBone &posedBone, const FxName &other)
{
    if (posedBone.name.entry)
        return *posedBone.name.entry == *other.entry;
    posedBone.name.entry = FxName::NullName.entry;
    return *static_cast<FxRefString **volatile &>(posedBone.name.entry) == *other.entry;
}

// Rebuilds this bone's poses, storing translation and scale relative to the base pose.
// FUNCTION: 0x00A18F60
void FxMasterBoneListEntry::FUN_00A18F60(FxFaceGraph *graph, FxCompiledFaceGraph *compiled)
{
    {
        FxArray<FxMasterBonePose> old;
        FxSwap(old.data, poses.data);
        FxSwap(old.capacity, poses.capacity);
        FxSwap(old.count, poses.count);
    }

    unsigned int count = 0;
    BonePoseIterator current = BeginBonePoses(graph);
    BonePoseIterator last = EndBonePoses(graph);
    for (; current != last; ++current)
    {
        FxFaceGraphNode *node = *current;
        if (node)
        {
            FxClass *type = BonePoseClass();
            FxClass *actual = node->vf00();
            if (!actual || !actual->FUN_00A0DBA0(type))
                node = 0;
        }
        else
        {
            node = 0;
        }

        FxBonePoseNode *pose = static_cast<FxBonePoseNode *>(node);
        for (unsigned int i = 0, num = pose->bones.count; i < num; ++i)
        {
            if (PoseNameMatches(pose->bones.data[i], bone.name))
                ++count;
        }
    }

    poses.Reserve(count);
    for (current = BeginBonePoses(graph); current != last; ++current)
    {
        FxBonePoseNode *node = static_cast<FxBonePoseNode *>(*current);
        for (unsigned int i = 0, num = node->bones.count; i < num; ++i)
        {
            FxBone &posedBone = node->bones.data[i];
            if (posedBone.name == bone.name)
            {
                FxMasterBonePose pose(compiled->FUN_00A1AB50(node->name), posedBone.name,
                                      SubtractBoneVectors(posedBone.field8, bone.field8).values, posedBone.field14,
                                      SubtractBoneVectors(posedBone.field24, bone.field24).values);
                poses.PushBack(pose);
            }
        }
    }
}

// FUNCTION: 0x00A192E0
void FUN_00A192E0(FxArchive &archive, FxMasterBoneListEntry &entry)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        int version = 2;
        archive.FUN_00A0E2E0(reinterpret_cast<unsigned short &>(version));
    }
    FxBone *bone = &entry.bone;
    bone->Serialize(archive);
    entry.poses.Serialize(SerializeQuaternion(archive, &entry.inverseRotation.w)
                              .FUN_00A0E350(entry.index)
                              .FUN_00A0E3C0(entry.defaultWeight));
}

// FUNCTION: 0x00A193A0
void CopyConstructMasterBoneEntry(FxMasterBoneListEntry *destination, const FxMasterBoneListEntry *source)
{
    new (destination) FxMasterBoneListEntry(*source);
}

// FUNCTION: 0x00A193F0
void FUN_00A193F0(FxMasterBoneListEntry *storage)
{
    new (storage) FxMasterBoneListEntry;
}

// FUNCTION: 0x00A19440
void DestroyMasterBoneEntries(FxMasterBoneListEntry *first, FxMasterBoneListEntry *end)
{
    for (; first != end; ++first)
    {
        if (first)
            first->~FxMasterBoneListEntry();
    }
}

} // namespace Face
} // namespace OC3Ent
