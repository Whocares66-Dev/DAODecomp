#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include <intrin.h>
#include <new>
#include <string.h>
#pragma hdrstop

namespace OC3Ent
{
namespace Face
{
template <> __forceinline FxArray<FxFaceGraphNodeGroup>::FxArray(unsigned length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNodeGroup *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

void DestroyNodeGroups(FxFaceGraphNodeGroup *first, FxFaceGraphNodeGroup *last);

template <> __forceinline FxArray<FxFaceGraphNode *>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxFaceGraphNode *));
    data = 0;
    count = 0;
    capacity = 0;
}

// This copy folds with the dword-array copy at 0x00A156C0. Keep it visible to
// VC8 so PushBack's callers can retain the known contents of a temporary group.
template <> __declspec(noinline) FxArray<FxFaceGraphNode *>::FxArray(const FxArray &source)
{
    unsigned length = source.count;
    FxFaceGraphNode **storage = length == 0 ? 0 : static_cast<FxFaceGraphNode **>(FxAlloc(length * sizeof(*storage)));
    data = storage;
    capacity = length;
    count = 0;
    while (count < source.count)
    {
        FxFaceGraphNode **destination = data + count;
        if (destination)
            *destination = source.data[count];
        ++count;
    }
}

__forceinline FxFaceGraphNodeGroup::FxFaceGraphNodeGroup(const FxFaceGraphNodeGroup &other)
    : nodeType(other.nodeType), nodes(other.nodes)
{
}

template <> __forceinline FxArray<FxFaceGraphNodeGroup>::~FxArray()
{
    DestroyNodeGroups(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

extern FxClass *g_fxObjectClass;

FxObject *FUN_00A162A0();

FxClass *g_fxFaceGraphClass;

// FUNCTION: 0x00A15690
int FxFaceGraph::FindNodeTypeIndex(FxClass *key)
{
    return FindNodeType(key);
}

template <> __forceinline FxArray<FxFaceGraphNode *>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxFaceGraphNode **>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

FxArchive &FUN_00A11620(FxArchive &, FxFaceGraphNode *&);

static __forceinline bool WriteNodes(FxArray<FxFaceGraphNode *> &nodes, FxArchive &archive, unsigned &count)
{
    if (archive.mode == 4 || archive.mode == 2 || archive.mode == 3)
    {
        for (unsigned i = 0; i < count; ++i)
            FUN_00A11620(archive, nodes.data[i]);
        return true;
    }
    return false;
}

// FUNCTION: 0x00A156C0
template <> FxArray<unsigned int>::FxArray(const FxArray &source)
{
    unsigned int length = source.count;
    unsigned int *storage;
    if (length == 0)
        storage = 0;
    else
        storage = static_cast<unsigned int *>(FxAlloc(length * sizeof(unsigned int)));
    data = storage;
    capacity = length;
    count = 0;
    while (count < source.count)
    {
        unsigned int *destination = data + count;
        if (destination)
            *destination = source.data[count];
        ++count;
    }
}

// FUNCTION: 0x00A15730
void FxFaceGraphNodeGroup::Clear()
{
    FxFree(nodes.data, nodes.capacity * sizeof(FxFaceGraphNode *));
    nodes.data = 0;
    nodes.count = 0;
    nodes.capacity = 0;
}

template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::PushBack(FxFaceGraphNode *const &value)
{
    FxPushBackPointer(*this, value);
}

// FUNCTION: 0x00A15760
bool FxFaceGraphNodeGroup::AddNode(FxFaceGraphNode *node)
{
    FxFaceGraphNode *saved = node;
    bool added = false;
    const FxClass *expected = nodeType;
    const FxClass *actual = saved->vf00();
    if (actual && actual->IsSameType(expected))
    {
        FxArray<FxFaceGraphNode *> *group = &nodes;
        unsigned size = group->count;
        unsigned index = 0;
        if (size > 0)
        {
            FxFaceGraphNode **current = group->data;
            do
            {
                if (saved == *current)
                    goto found;
                ++index;
                ++current;
            } while (index < size);
        }
        goto append;
    found:
        if (index == ~0u)
        {
        append:
            group->PushBack(node);
            added = true;
        }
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

template <> void FxArray<FxFaceGraphNodeGroup>::Clear();

template <> void FxArray<FxFaceGraphNodeGroup>::PushBack(const FxFaceGraphNodeGroup &item);

template <> __forceinline void FxArray<FxFaceGraphNode *>::Clear()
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
    unsigned j = 0;
    if (clear)
    {
        for (unsigned i = 0; i < n; ++i)
        {
            FxFaceGraphNode *node = nodes.data[i];
            if (node)
            {
                void *p = static_cast<FxFaceGraphNode **volatile &>(node->nodes.data);
                static_cast<FxFaceGraphNode **volatile &>(node->nodes.data) = 0;
                unsigned size = static_cast<unsigned volatile &>(node->nodes.capacity);
                static_cast<unsigned volatile &>(node->nodes.capacity) = 0;
                static_cast<unsigned volatile &>(node->nodes.count) = 0;
                FxFree(p, size * 4);
            }
        }
    }
    for (unsigned i = 0; i < n; ++i)
    {
        FxFaceGraphNode *node = nodes.data[i];
        if (node)
        {
            for (unsigned end = node->links.count; j < end; ++j)
            {
                FxFaceGraphNodeLink *link = node->links.data + j;
                FxFaceGraphNode *found = 0;
                FxFaceGraphNode *indexed = 0;
                if (hash)
                {
                    hash->Find(link->nameA.GetCString(), indexed);
                    found = indexed;
                }
                node->links.data[j].SetNode(found);
                if (found)
                    found->nodes.PushBack(node);
            }
        }
        j = 0;
    }
}

// FUNCTION: 0x00A15960
void DestroyNodeGroups(FxFaceGraphNodeGroup *first, FxFaceGraphNodeGroup *last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->~FxFaceGraphNodeGroup();
    }
}

template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

// FUNCTION: 0x00A159B0
template <> FxArchive &FxArray<FxFaceGraphNode *>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        archive.operator<<(version.value);
    }
    unsigned length = count;
    archive.operator<<(length);
    if (!WriteNodes(*this, archive, length))
    {
        unsigned initial = length;
        FxArray pending(initial);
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
            FxFaceGraphNodeGroup *source = data + pending.count;
            FxFaceGraphNodeGroup *destination = pending.data + pending.count;
            new (destination) FxFaceGraphNodeGroup(*source);
            ++pending.count;
        }
        FxFaceGraphNodeGroup *old = data;
        data = pending.data;
        pending.data = old;
        unsigned oldCapacity = capacity;
        capacity = pending.capacity;
        pending.capacity = oldCapacity;
        unsigned oldCount = count;
        count = pending.count;
        pending.count = oldCount;
    }
}

// FUNCTION: 0x00A15BF0
template <> void FxArray<FxFaceGraphNodeGroup>::PushBack(const FxFaceGraphNodeGroup &item)
{
    if (count >= capacity)
    {
        unsigned length = capacity == 0 ? 1 : capacity * 2;
        FxArray replacement(length);
        FxFaceGraphNodeGroup *data = replacement.data;
        while (replacement.count < count)
        {
            const FxFaceGraphNodeGroup &source = this->data[replacement.count];
            FxFaceGraphNodeGroup *destination = data + replacement.count;
            new (destination) FxFaceGraphNodeGroup(source);
            ++replacement.count;
        }
        FUN_00A15800(data + replacement.count, &item);
        ++replacement.count;
        FxSwap(this->data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        FxSwap(count, replacement.count);
    }
    else
    {
        FUN_00A15800(data + count, &item);
        ++count;
    }
}

template <class T> static __forceinline void ConstructInline(T *destination, const T &source)
{
    new (destination) T(&source);
}

template <> __forceinline FxArray<FxUnknown_00A09060::Entry>::FxArray(unsigned length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxUnknown_00A09060::Entry *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

template <> __forceinline FxArray<FxUnknown_00A09060::Entry>::~FxArray()
{
    FxArray<FxUnknown_00A09060::Entry>::DestroyRange16(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

void ConstructInternedNameEntry(FxUnknown_00A09060::Entry *storage, const FxUnknown_00A09060::Entry *source);

static __forceinline void PushBackHashEntry(FxArray<FxUnknown_00A09060::Entry> &array,
                                            const FxUnknown_00A09060::Entry &entry)
{
    if (array.count >= array.capacity)
    {
        unsigned length = array.capacity == 0 ? 1 : array.capacity * 2;
        FxArray<FxUnknown_00A09060::Entry> replacement(length);
        while (replacement.count < array.count)
        {
            ConstructInline(replacement.data + replacement.count, array.data[replacement.count]);
            ++replacement.count;
        }
        ConstructInternedNameEntry(replacement.data + replacement.count, &entry);
        ++replacement.count;
        FxSwap(array.data, replacement.data);
        FxSwap(array.capacity, replacement.capacity);
        FxSwap(array.count, replacement.count);
    }
    else
    {
        ConstructInternedNameEntry(array.data + array.count, &entry);
        ++array.count;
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
            first->~Entry();
}

// FUNCTION: 0x00A15EE0
template <> void FxArray<FxFaceGraphNodeGroup>::Clear()
{
    DestroyNodeGroups(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Registers a graph node's runtime class, reusing an empty type entry when possible.
// FUNCTION: 0x00A15F20
void FxFaceGraph::RegisterNodeType(FxFaceGraphNode *node)
{
    FxClass *type = node->vf00();
    if (FindNodeType(type) != (unsigned)-1)
        return;
    unsigned count = entries.count;
    FxFaceGraphNodeGroup *group;
    for (unsigned i = 0; i < count; ++i)
    {
        group = entries.data + i;
        if (!group->nodeType)
        {
            group->nodeType = type;
            return;
        }
    }
    entries.PushBack(FxFaceGraphNodeGroup(node->vf00()));
}

// Inserts a node name and slot into a hash bucket unless it is already present.
// FUNCTION: 0x00A16010
bool FxFaceGraphNodeHash::Insert(const char *text, FxFaceGraphNode **slot)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxArray<FxFaceGraphNodeHashEntry> &bucket = buckets[hash & 0x7ff];
    FxFaceGraphNodeHashEntry *p = bucket.data;
    FxFaceGraphNodeHashEntry *end = p + bucket.count;
    for (;;)
    {
        if (p == end)
        {
            if (bucket.count)
                ++collisions;
            ++count;
            FxString str(text, 0xffffffff);
            FxFaceGraphNodeHashEntry e(str, *slot);
            bucket.PushBack(e);
            return true;
        }
        if (p->name == text)
        {
            ++hits;
            return false;
        }
        ++p;
    }
}

// FUNCTION: 0x00A16150
FxFaceGraph::FxFaceGraph() : nodes(0u), entries(0u)
{
    hash = 0;
}

// FUNCTION: 0x00A161B0
void FxFaceGraph::RebuildNodeGroups(bool clear)
{
    if (clear)
    {
        FxFaceGraphNodeGroup *old = *(FxFaceGraphNodeGroup *volatile *)&entries.data;
        *(FxFaceGraphNodeGroup *volatile *)&entries.data = 0;
        unsigned oldCapacity = *(volatile unsigned *)&entries.capacity;
        *(volatile unsigned *)&entries.capacity = 0;
        unsigned oldCount = *(volatile unsigned *)&entries.count;
        *(volatile unsigned *)&entries.count = 0;
        DestroyNodeGroups(old, old + oldCount);
        FxFree(old, oldCapacity * 16);
    }
    unsigned n = nodes.count;
    for (unsigned i = 0; i < n; ++i)
    {
        FxFaceGraphNode *node = nodes.data[i];
        RegisterNodeType(node);
        const FxClass *type = node->vf00();
        if (type)
        {
            unsigned size = entries.count;
            for (unsigned j = 0; j < size; ++j)
            {
                if (entries.data[j].nodeType == type)
                {
                    if (j != (unsigned)-1)
                        entries.data[j].AddNode(node);
                    break;
                }
            }
        }
    }
}

// FUNCTION: 0x00A16270
FxFaceGraphNodeHash::FxFaceGraphNodeHash() : count(0), removed(0), collisions(0), hits(0)
{
}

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
    FxFaceGraphNode **data = static_cast<FxFaceGraphNode **volatile &>(nodes.data);
    static_cast<FxFaceGraphNode **volatile &>(nodes.data) = 0;
    unsigned int capacity = static_cast<volatile unsigned int &>(nodes.capacity);
    static_cast<volatile unsigned int &>(nodes.capacity) = 0;
    static_cast<volatile unsigned int &>(nodes.count) = 0;
    FxFree(data, capacity * sizeof(*data));
    if (hash)
        hash->Clear();
    FxFaceGraphNodeGroup *groups = static_cast<FxFaceGraphNodeGroup *volatile &>(entries.data);
    static_cast<FxFaceGraphNodeGroup *volatile &>(entries.data) = 0;
    unsigned int groupCapacity = static_cast<volatile unsigned int &>(entries.capacity);
    static_cast<volatile unsigned int &>(entries.capacity) = 0;
    unsigned int groupCount = static_cast<volatile unsigned int &>(entries.count);
    static_cast<volatile unsigned int &>(entries.count) = 0;
    DestroyNodeGroups(groups, groups + groupCount);
    FxFree(groups, groupCapacity * sizeof(*groups));
}

// FUNCTION: 0x00A16450
void FxFaceGraph::Serialize(FxArchive &arc)
{
    if (arc.IsLoading())
    {
        Clear();
    }

    FxObject::Serialize(arc);
    unsigned short version = arc.SerializeClassVersion("FxFaceGraph", 0, 0);
    nodes.Serialize(arc);

    if (arc.IsLoading())
    {
        unsigned int numNodes = nodes.count;
        if (numNodes > 0)
        {
            hash = new FxFaceGraphNodeHash();
        }
        for (unsigned int i = 0; i < numNodes; ++i)
        {
            FxFaceGraphNode *&node = nodes.data[i];
            FxFaceGraphNode *n = node;
            hash->Insert(n->name.GetAsString().c_str(), &node);
        }
    }

    if (version >= 1)
    {
        unsigned int count = entries.count;
        unsigned int elementCount;
        arc.operator<<(count);
        if (arc.IsSaving())
        {
            for (unsigned int i = 0; i < count; ++i)
            {
                FxFaceGraphNodeGroup &group = entries.data[i];
                unsigned int x = group.nodes.count;
                arc.operator<<(x);
            }
        }
        else if (arc.IsLoading())
        {
            FxArray<FxFaceGraphNodeGroup> &groups = entries;
            groups.Reserve(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                elementCount = 0;
                arc.operator<<(elementCount);
                groups.PushBack(FxFaceGraphNodeGroup());
                unsigned int num = elementCount;
                FxFaceGraphNodeGroup &back = groups.data[groups.count - 1];
                back.nodes.Clear();
                back.nodes.Reserve(num);
            }
        }
    }

    if (arc.IsLoading())
    {
        Relink(version < 1);
        RebuildNodeGroups(version < 1);
    }
}

// FUNCTION: 0x00A166D0
FxClass *FxFaceGraph::vf00()
{
    FxClass *type = g_fxFaceGraphClass;
    if (!type)
        g_fxFaceGraphClass = type = FxFaceGraph::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A166F0
void FxFaceGraph::vf04()
{
    FxClass *type = g_fxFaceGraphClass;
    if (!type)
        g_fxFaceGraphClass = type = FxFaceGraph::ConstructClassDesc();
    type->GetCurrentVersion();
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

inline __declspec(noinline) bool FxHashTable::Find(const char *text, FxFaceGraphNode *&out)
{
    FxFaceGraphNodeHash *self = static_cast<FxFaceGraphNodeHash *>(this);
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = text[i] + hash * 33;
    FxArray<FxFaceGraphNodeHashEntry> *bucket = &self->buckets[hash & 0x7ff];
    FxFaceGraphNodeHashEntry *entry = bucket->data;
    FxFaceGraphNodeHashEntry *end = entry + bucket->count;
    for (; entry != end; ++entry)
    {
        if (entry->name == text)
        {
            ++self->hits;
            out = entry->node;
            return true;
        }
    }
    return false;
}

void FUN_00A1AB10(FxArchive::ClassVersion *first, FxArchive::ClassVersion *end);

// Folded with FxArray<FxArchive::ClassVersion>::~FxArray at 0x00A09450.
template <> FxArray<FxFaceGraphNodeHashEntry>::~FxArray()
{
    FUN_00A1AB10(reinterpret_cast<FxArchive::ClassVersion *>(data),
                 reinterpret_cast<FxArchive::ClassVersion *>(data + count));
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// Folded with FxCompiledFaceGraphHash::~FxCompiledFaceGraphHash at 0x00A1B900.
FxFaceGraphNodeHash::~FxFaceGraphNodeHash()
{
    Clear();
}

} // namespace Face
} // namespace OC3Ent
