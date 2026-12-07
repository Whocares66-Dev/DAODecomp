#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBonePoseNode.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxMasterBoneList.h"
#include "dao_vc8_intrin.h"
#include <new>

namespace OC3Ent
{
namespace Face
{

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

static inline void SwapPosePtr(FxMasterBonePose *&a, FxMasterBonePose *&b)
{
    FxMasterBonePose *tmp = a;
    a = b;
    b = tmp;
}

static inline void SwapUint(unsigned &a, unsigned &b)
{
    unsigned tmp = a;
    a = b;
    b = tmp;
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
        SwapPosePtr(data, replacement.data);
        SwapUint(capacity, replacement.capacity);
        SwapUint(count, replacement.count);
    }
    else
    {
        ConstructMasterBonePose(data + count, &value);
        ++count;
    }
}

template <> __forceinline FxArray<FxMasterBoneListEntry>::FxArray(unsigned int length)
{
    data = AllocateArrayStorage<FxMasterBoneListEntry>(length);
    capacity = length;
    count = 0;
}

// Serializes each pose's index and bone, replacing the array when loading.
// FUNCTION: 0x00A18AD0
template <> FxArchive &FxArray<FxMasterBonePose>::Serialize(FxArchive &archive)
{
    union {
        unsigned int version;
        unsigned int index;
        unsigned int capacity;
        unsigned short archiveVersion;
    } local;

    FxArchive *ar = &archive;
    if (ar->GetArchiveVersion() < 1700 && ar->IsLoading())
    {
        local.version = 0;
        ar->operator<<(local.archiveVersion);
    }

    unsigned length = count;
    ar->operator<<(length);
    unsigned offset = 0;
    if (ar->IsSaving())
    {
        for (local.index = 0; local.index < length; ++local.index, ++offset)
        {
            FxMasterBonePose *pose = data + offset;
            FxBone *bone = &pose->bone;
            FxArchive &stream = ar->operator<<(pose->index);
            bone->Serialize(stream);
        }
        return *ar;
    }

    {
        FxArrayStorage<FxMasterBonePose> replacement(length, local.capacity, offset);
        unsigned allocated = replacement.capacity;
        if (length > 0)
        {
            FxMasterBonePose *pose = replacement.data;
            for (unsigned i = 0; i < length; ++i, ++pose)
            {
                FUN_00A186E0(pose);
                FxArchive &stream = ar->operator<<(pose->index);
                pose->bone.Serialize(stream);
            }
            allocated = local.capacity;
        }

        FxMasterBonePose *oldData = data;
        static_cast<FxMasterBonePose *volatile &>(data) = replacement.data;
        static_cast<FxMasterBonePose *volatile &>(replacement.data) = oldData;
        unsigned oldCapacity = capacity;
        static_cast<unsigned volatile &>(capacity) = allocated;
        static_cast<unsigned volatile &>(replacement.capacity) = oldCapacity;
        unsigned oldCount = count;
        static_cast<unsigned volatile &>(replacement.count) = oldCount;
        count = length;
    }
    return *ar;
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

// FUNCTION: 0x00A18D60
FxMasterBoneListEntry::FxMasterBoneListEntry(const FxBone &source)
    : bone(source), inverseRotation(source.rotation.GetInverse()), index(0x7fffffff), defaultWeight(1.0f), weight(1.0f),
      poses(0)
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

extern FxClass *g_fxBonePoseNodeClass;
extern FxClass *g_fxFaceGraphNodeClass;
FxClass *FUN_00A150F0();

static __forceinline FxClass *BonePoseClass()
{
    if (!g_fxBonePoseNodeClass)
        g_fxBonePoseNodeClass = FUN_00A150F0();
    return g_fxBonePoseNodeClass;
}

static __forceinline FxClass *GraphNodeClass()
{
    if (!g_fxFaceGraphNodeClass)
        g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc();
    return g_fxFaceGraphNodeClass;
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
} // namespace

static __forceinline BonePoseIterator BeginBonePoses(FxFaceGraph *graph)
{
    FxClass *type = BonePoseClass();
    if (type != GraphNodeClass())
    {
        int index = graph->FindNodeTypeIndex(type);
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
        int index = graph->FindNodeTypeIndex(type);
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
void FxMasterBoneListEntry::LinkToFaceGraph(FxFaceGraph *graph, FxCompiledFaceGraph *compiled)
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
            if (!actual || !actual->IsKindOf(type))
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
                FxMasterBonePose pose(compiled->FindNodeIndex(node->name), posedBone.name,
                                      posedBone.position - bone.position, posedBone.rotation,
                                      posedBone.scale - bone.scale);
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
        archive.operator<<(reinterpret_cast<unsigned short &>(version));
    }
    FxBone *bone = &entry.bone;
    bone->Serialize(archive);
    entry.poses.Serialize((archive << entry.inverseRotation).operator<<(entry.index).operator<<(entry.defaultWeight));
}

// FUNCTION: 0x00A19360
void FxMasterBoneList::LinkToFaceGraph(FxFaceGraph *graph, FxCompiledFaceGraph *compiled)
{
    unsigned i = 0;
    unsigned n = bones.count;
    if (n > 0)
    {
        do
        {
            bones.data[i].LinkToFaceGraph(graph, compiled);
            ++i;
        } while (--n != 0);
    }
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
            first->FxMasterBoneListEntry::~FxMasterBoneListEntry();
    }
}

// FUNCTION: 0x00A194B0
template <> void FxArray<FxMasterBoneListEntry>::Clear()
{
    DestroyMasterBoneEntries(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A194F0
template <> void FxArray<FxMasterBoneListEntry>::Reserve(unsigned int n)
{
    if (n > capacity)
    {
        FxArray pending(n);
        while (pending.count < count)
        {
            const FxMasterBoneListEntry *source = data + pending.count;
            FxMasterBoneListEntry *destination = pending.data + pending.count;
            new (destination) FxMasterBoneListEntry(*source);
            ++pending.count;
        }
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
}

// FUNCTION: 0x00A195D0
template <> void FxArray<FxMasterBoneListEntry>::PushBack(const FxMasterBoneListEntry &value)
{
    if (count >= capacity)
    {
        unsigned int n = capacity == 0 ? 1 : capacity * 2;
        FxArray pending(n);
        while (pending.count < count)
        {
            const FxMasterBoneListEntry *source = data + pending.count;
            FxMasterBoneListEntry *destination = pending.data + pending.count;
            new (destination) FxMasterBoneListEntry(*source);
            ++pending.count;
        }
        CopyConstructMasterBoneEntry(pending.data + pending.count, &value);
        ++pending.count;
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
    else
    {
        CopyConstructMasterBoneEntry(data + count, &value);
        ++count;
    }
}

template <class T> static __forceinline T ReplaceArrayValue(T &destination, T value)
{
    T previous = destination;
    destination = value;
    return previous;
}

// FUNCTION: 0x00A19710
template <> FxArchive &FxArray<FxMasterBoneListEntry>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 0x6a4 && archive.IsLoading())
    {
        unsigned short version = 0;
        archive.operator<<(version);
    }
    unsigned int length = count;
    archive.operator<<(length);
    bool saving = archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
    if (saving)
    {
        for (unsigned int i = 0; i < length; ++i)
            FUN_00A192E0(archive, data[i]);
    }
    if (!saving)
    {
        unsigned int allocated = length;
        FxArray replacement(allocated);
        for (unsigned int i = 0; i < length; ++i)
        {
            FUN_00A193F0(replacement.data + i);
            FUN_00A192E0(archive, replacement.data[i]);
        }
        replacement.data = ReplaceArrayValue(data, replacement.data);
        replacement.capacity = ReplaceArrayValue(capacity, allocated);
        replacement.count = ReplaceArrayValue(count, length);
    }
    return archive;
}

// FUNCTION: 0x00A19870
FxMasterBoneList::~FxMasterBoneList()
{
    _ReadWriteBarrier();
}

// FUNCTION: 0x00A198B0
FxMasterBoneList::FxMasterBoneList()
{
}
// FUNCTION: 0x00A19920
FxArchive &operator<<(FxArchive &archive, FxMasterBoneList &list)
{
    unsigned short version = archive.SerializeClassVersion("FxMasterBoneList", 1, 2);
    if (version < 2)
    {
        if (archive.IsLoading())
        {
            FxArray<FxMasterBoneListEntry> &bones = list.bones;
            FxMasterBoneListEntry *data = static_cast<FxMasterBoneListEntry *volatile &>(bones.data);
            static_cast<FxMasterBoneListEntry *volatile &>(bones.data) = 0;
            unsigned int capacity = static_cast<volatile unsigned int &>(bones.capacity);
            static_cast<volatile unsigned int &>(bones.capacity) = 0;
            unsigned int count = static_cast<volatile unsigned int &>(bones.count);
            static_cast<volatile unsigned int &>(bones.count) = 0;
            DestroyMasterBoneEntries(data, data + count);
            FxFree(data, capacity * sizeof(*data));
            unsigned int length = 0;
            archive.operator<<(length);
            bones.Reserve(length);
            for (unsigned int i = 0; i < length; ++i)
            {
                FxBone bone;
                static_cast<FxNamedObject &>(bone).Serialize(archive);
                FxMasterBoneListEntry entry(bone);
                unsigned int index;
                archive.operator<<(index);
                entry.index = index;
                if (version >= 1)
                {
                    float weight;
                    archive.operator<<(weight);
                    entry.defaultWeight = weight;
                }
                bones.PushBack(entry);
            }
        }
    }
    else
    {
        list.bones.Serialize(archive);
    }
    return archive;
}

} // namespace Face
} // namespace OC3Ent
