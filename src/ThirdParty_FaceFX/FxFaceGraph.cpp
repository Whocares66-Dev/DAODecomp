#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include "OC3Ent/Face/FxLinkFn.h"
#include <new>
#include <string.h>

namespace OC3Ent
{
namespace Face
{
template <> inline FxArray<FxFaceGraphNodeGroup>::FxArray(unsigned length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNodeGroup *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

// This object instantiates the array copy for node pointers and dwords.
// The linker folds the two copies at 0x00A156C0.
template <class T> FxArray<T>::FxArray(const FxArray &source)
{
    unsigned length = source.count;
    data = AllocateArrayStorage<T>(length);
    capacity = length;
    count = 0;
    while (count < source.count)
    {
        new (data + count) T(source.data[count]);
        ++count;
    }
}

template FxArray<FxFaceGraphNode *>::FxArray(const FxArray &);

extern FxClass *g_fxObjectClass;

FxClass *g_fxFaceGraphClass;

// FUNCTION: 0x00A15690
int FxFaceGraph::FindNodeTypeIndex(FxClass *key)
{
    return FindNodeType(key);
}

// FUNCTION: 0x00A156C0 OC3Ent::Face::FxArray<unsigned int>::FxArray
template FxArray<unsigned int>::FxArray(const FxArray &);

// FUNCTION: 0x00A15730
void FxFaceGraphNodeGroup::Clear()
{
    FxFree(nodes.data, nodes.capacity * sizeof(FxFaceGraphNode *));
    nodes.data = 0;
    nodes.count = 0;
    nodes.capacity = 0;
}

static inline unsigned FindNode(const FxArray<FxFaceGraphNode *> &nodes, FxFaceGraphNode *node)
{
    for (unsigned i = 0; i < nodes.count; ++i)
        if (node == nodes.data[i])
            return i;
    return ~0u;
}

// FUNCTION: 0x00A15760
bool FxFaceGraphNodeGroup::AddNode(FxFaceGraphNode *node)
{
    bool added = false;
    const FxClass *expected = nodeType;
    const FxClass *actual = node->vf00();
    if (actual && actual->IsSameType(expected) && FindNode(nodes, node) == ~0u)
    {
        nodes.PushBack(node);
        added = true;
    }
    return added;
}

// FUNCTION: 0x00A157E0
template <> FxArray<char>::~FxArray()
{
    FxFree(data, capacity);
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A15800
void FUN_00A15800(FxFaceGraphNodeGroup *destination, const FxFaceGraphNodeGroup *source)
{
    new (destination) FxFaceGraphNodeGroup(*source);
}

template <> inline void FxArray<FxFaceGraphNode *>::Clear()
{
    FxArray empty;
    FxSwap(data, empty.data);
    FxSwap(capacity, empty.capacity);
    FxSwap(count, empty.count);
}

// FUNCTION: 0x00A15860
void FxFaceGraph::Relink(bool clear)
{
    unsigned n = nodes.count;
    if (clear)
    {
        for (unsigned i = 0; i < n; ++i)
        {
            FxFaceGraphNode *node = nodes.data[i];
            if (node)
                node->nodes.Clear();
        }
    }
    for (unsigned i = 0; i < n; ++i)
    {
        FxFaceGraphNode *node = nodes.data[i];
        if (!node)
            continue;
        for (unsigned j = 0, end = node->links.count; j < end; ++j)
        {
            FxFaceGraphNodeLink &link = node->links.data[j];
            FxFaceGraphNode *found = 0;
            if (hash)
                hash->Find(link.nameA.GetCString(), found);
            node->links.data[j].SetNode(found);
            if (found)
                found->nodes.PushBack(node);
        }
    }
}

// FUNCTION: 0x00A15960
void DestroyNodeGroups(FxFaceGraphNodeGroup *first, FxFaceGraphNodeGroup *last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->FxFaceGraphNodeGroup::~FxFaceGraphNodeGroup();
    }
}

static inline void FreeNodeGroups(FxArray<FxFaceGraphNodeGroup> &groups)
{
    DestroyNodeGroups(groups.data, groups.data + groups.count);
    FxFree(groups.data, groups.capacity * sizeof(*groups.data));
    groups.data = 0;
    groups.count = 0;
    groups.capacity = 0;
}

template <> inline FxArray<FxFaceGraphNodeGroup>::~FxArray()
{
    FreeNodeGroups(*this);
}

// FUNCTION: 0x00A159B0
template <> FxArchive &FxArray<FxFaceGraphNode *>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        unsigned short version = 0;
        archive << version;
    }
    unsigned length = count;
    archive << length;
    if (archive.IsSaving())
    {
        for (unsigned i = 0; i < length; ++i)
            FUN_00A11620(archive, data[i]);
    }
    else
    {
        FxArray pending(length);
        for (unsigned i = 0; i < length; ++i)
            FUN_00A11620(archive, pending.data[i]);
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        count = length;
    }
    return archive;
}

// FUNCTION: 0x00A15B00
template <> void FxArray<FxFaceGraphNodeGroup>::Reserve(unsigned length)
{
    if (length > capacity)
    {
        FxArray pending(length);
        while (pending.count < count)
        {
            const FxFaceGraphNodeGroup &source = data[pending.count];
            FxFaceGraphNodeGroup *destination = pending.data + pending.count;
            new (destination) FxFaceGraphNodeGroup(source);
            ++pending.count;
        }
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
}

// FUNCTION: 0x00A15BF0
template <> void FxArray<FxFaceGraphNodeGroup>::PushBack(const FxFaceGraphNodeGroup &item)
{
    if (count >= capacity)
    {
        unsigned length = capacity == 0 ? 1 : capacity * 2;
        FxArray replacement(length);
        while (replacement.count < count)
        {
            const FxFaceGraphNodeGroup &source = data[replacement.count];
            FxFaceGraphNodeGroup *destination = replacement.data + replacement.count;
            new (destination) FxFaceGraphNodeGroup(source);
            ++replacement.count;
        }
        FUN_00A15800(replacement.data + replacement.count, &item);
        ++replacement.count;
        FxSwap(data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        FxSwap(count, replacement.count);
    }
    else
    {
        FUN_00A15800(data + count, &item);
        ++count;
    }
}

// Appends an interned name entry. The executable folds this specialization
// with the corresponding graph hash bucket appends.
// FUNCTION: 0x00A15D40
template <> void FxArray<FxUnknown_00A09060::Entry>::PushBack(const FxUnknown_00A09060::Entry &entry)
{
    PushBackHashEntry(*this, entry);
}

// Folded with the ClassVersion entry destruction loop at 0x00A1AB10.
template <>
void FxArray<FxUnknown_00A09060::Entry>::DestroyRange16(FxUnknown_00A09060::Entry *first,
                                                        FxUnknown_00A09060::Entry *end)
{
    for (; first != end; ++first)
        if (first)
            first->FxUnknown_00A09060::Entry::~Entry();
}

// FUNCTION: 0x00A15EE0
template <> void FxArray<FxFaceGraphNodeGroup>::Clear()
{
    FreeNodeGroups(*this);
}

// Registers a graph node's runtime class, reusing an empty type entry when possible.
// FUNCTION: 0x00A15F20
void FxFaceGraph::RegisterNodeType(FxFaceGraphNode *node)
{
    FxClass *type = node->vf00();
    if (FindNodeType(type) != ~0u)
        return;
    unsigned count = entries.count;
    for (unsigned i = 0; i < count; ++i)
    {
        FxFaceGraphNodeGroup &group = entries.data[i];
        if (!group.nodeType)
        {
            group.nodeType = type;
            return;
        }
    }
    entries.PushBack(FxFaceGraphNodeGroup(node->vf00()));
}

// The node and compiled hash insertions fold at 0x00A16010.
// FUNCTION: 0x00A16010 OC3Ent::Face::FxHashTable<OC3Ent::Face::FxFaceGraphNodeHashEntry, OC3Ent::Face::FxFaceGraphNode *>::Insert
template bool FxFaceGraphNodeHash::Insert(const char *, FxFaceGraphNode *const &);

// FUNCTION: 0x00A16150
FxFaceGraph::FxFaceGraph() : nodes(0u), entries(0u)
{
    hash = 0;
}

static inline void ResetNodeGroups(FxArray<FxFaceGraphNodeGroup> &groups)
{
    FxArray<FxFaceGraphNodeGroup> empty;
    FxSwap(groups.data, empty.data);
    FxSwap(groups.capacity, empty.capacity);
    FxSwap(groups.count, empty.count);
}

// FUNCTION: 0x00A161B0
void FxFaceGraph::RebuildNodeGroups(bool clear)
{
    if (clear)
        ResetNodeGroups(entries);
    unsigned n = nodes.count;
    for (unsigned i = 0; i < n; ++i)
    {
        FxFaceGraphNode *node = nodes.data[i];
        RegisterNodeType(node);
        unsigned index = FindNodeType(node->vf00());
        if (index != ~0u)
            entries.data[index].AddNode(node);
    }
}

// FUNCTION: 0x00A16270 OC3Ent::Face::FxHashTable<OC3Ent::Face::FxFaceGraphNodeHashEntry, OC3Ent::Face::FxFaceGraphNode *>::FxHashTable
template FxFaceGraphNodeHash::FxHashTable();

// FUNCTION: 0x00A162A0
FxObject *FUN_00A162A0()
{
    return new FxFaceGraph;
}

// FUNCTION: 0x00A16310
FxClass *FxFaceGraph::ConstructClassDesc()
{
    return new FxClass("FxFaceGraph", 1,
                       g_fxObjectClass ? g_fxObjectClass : (g_fxObjectClass = FxObject::ConstructClassDesc()),
                       sizeof(FxFaceGraph), FUN_00A162A0);
}

// FUNCTION: 0x00A163A0
void FxFaceGraph::Clear()
{
    unsigned int count = nodes.count;
    for (unsigned int i = 0; i < count; ++i)
    {
        FxFaceGraphNode *node = nodes.data[i];
        unsigned int size = node->vf00()->GetSize();
        node->~FxFaceGraphNode();
        FxFree(node, size);
    }
    nodes.Clear();
    if (hash)
        hash->Clear();
    ResetNodeGroups(entries);
}

// FUNCTION: 0x00A16450
void FxFaceGraph::Serialize(FxArchive &arc)
{
    if (arc.IsLoading())
        Clear();

    FxObject::Serialize(arc);
    unsigned short version = arc.SerializeClassVersion("FxFaceGraph", false, 0);
    nodes.Serialize(arc);

    if (arc.IsLoading())
    {
        unsigned int numNodes = nodes.count;
        if (numNodes > 0)
            hash = new FxFaceGraphNodeHash();
        for (unsigned int i = 0; i < numNodes; ++i)
        {
            FxFaceGraphNode *&slot = nodes.data[i];
            FxFaceGraphNode *node = slot;
            hash->Insert(node->name.GetAsString().c_str(), slot);
        }
    }

    if (version >= 1)
    {
        unsigned int count = entries.count;
        arc << count;
        if (arc.IsSaving())
        {
            for (unsigned int i = 0; i < count; ++i)
            {
                FxFaceGraphNodeGroup &group = entries.data[i];
                unsigned int nodeCount = group.nodes.count;
                arc << nodeCount;
            }
        }
        else if (arc.IsLoading())
        {
            FxArray<FxFaceGraphNodeGroup> &groups = entries;
            groups.Reserve(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                unsigned int elementCount = 0;
                arc << elementCount;
                groups.PushBack(FxFaceGraphNodeGroup());
                unsigned int reservedNodes = elementCount;
                FxFaceGraphNodeGroup &back = groups.data[groups.count - 1];
                back.nodes.Clear();
                back.nodes.Reserve(reservedNodes);
            }
        }
    }

    if (arc.IsLoading())
    {
        Relink(version < 1);
        RebuildNodeGroups(version < 1);
    }
}

static inline FxClass *FaceGraphClass()
{
    if (!g_fxFaceGraphClass)
        g_fxFaceGraphClass = FxFaceGraph::ConstructClassDesc();
    return g_fxFaceGraphClass;
}

// FUNCTION: 0x00A166D0
FxClass *FxFaceGraph::vf00()
{
    return FaceGraphClass();
}

// FUNCTION: 0x00A166F0
void FxFaceGraph::vf04()
{
    FaceGraphClass()->GetCurrentVersion();
}

// FUNCTION: 0x00A16710
FxFaceGraph::~FxFaceGraph()
{
    Clear();
    if (hash)
    {
        delete hash;
        hash = 0;
    }
}

// FUNCTION: 0x00A167E0 OC3Ent::Face::FxFaceGraph::`scalar deleting destructor'

// Folded with the compiled node lookup at 0x00A1A920.
template bool FxFaceGraphNodeHash::Find(const char *, FxFaceGraphNode *&);

// Folded with FxArray<FxArchive::ClassVersion>::~FxArray at 0x00A09450.
template <> FxArray<FxFaceGraphNodeHashEntry>::~FxArray()
{
    DestroyRange16(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Folded with the compiled graph hash destructor at 0x00A1B900.
template FxFaceGraphNodeHash::~FxHashTable();

} // namespace Face
} // namespace OC3Ent
