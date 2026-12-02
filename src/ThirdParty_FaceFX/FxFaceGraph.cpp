#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxArchive.h"
#include <new>

bool FUN_00A08DE0(OC3Ent::Face::FxString &value, const char *text);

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

template <> FxArray<FxFaceGraphNodeHashEntry>::FxArray();
template <> void FxArray<FxFaceGraphNode *>::Reserve(unsigned length); // 0x00A10B20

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

extern FxClass *DAT_00C4BDA0;
FxClass *CreateFxObjectClass();
FxObject *FUN_00A162A0();

extern FxClass *DAT_00C4BDC4;
FxClass *CreateFxFaceGraphClass();

// FUNCTION: 0x00A15690
int FxFaceGraph::FUN_00A15690(FxClass *key)
{
    return FindNodeType(key);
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

// FUNCTION: 0x00A15800
void FUN_00A15800(FxFaceGraphNodeGroup *destination, const FxFaceGraphNodeGroup *source)
{
    new (destination) FxFaceGraphNodeGroup(*source);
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

// FUNCTION: 0x00A15EE0
template <> void FxArray<FxFaceGraphNodeGroup>::Clear()
{
    DestroyNodeGroups(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A16150
FxFaceGraph::FxFaceGraph()
{
    hash = 0;
    try
    {
    }
    catch (...)
    {
        throw;
    }
}

// FUNCTION: 0x00A161B0
void FxFaceGraph::FUN_00A161B0(bool clear)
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
FxClass *CreateFxFaceGraphClass()
{
    return new FxClass("FxFaceGraph", 1, DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
                       sizeof(FxFaceGraph), FUN_00A162A0);
}

// FUNCTION: 0x00A163A0
void FxFaceGraph::FUN_00A163A0()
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

template <> __forceinline void FxArray<FxFaceGraphNode *>::Clear()
{
    FxArray empty;
    FxSwap(data, empty.data);
    FxSwap(capacity, empty.capacity);
    FxSwap(count, empty.count);
}

// FUNCTION: 0x00A16450
void FxFaceGraph::Serialize(FxArchive &arc)
{
    if (arc.IsLoading())
    {
        FUN_00A163A0();
    }

    FxObject::Serialize(arc);
    unsigned short version = arc.FUN_00A0F520("FxFaceGraph", 0, 0);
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
            hash->FUN_00A16010(n->name.GetAsString().c_str(), &node);
        }
    }

    if (version >= 1)
    {
        unsigned int count = entries.count;
        unsigned int elementCount;
        arc.FUN_00A0E350(count);
        if (arc.IsSaving())
        {
            for (unsigned int i = 0; i < count; ++i)
            {
                FxFaceGraphNodeGroup &group = entries.data[i];
                unsigned int x = group.nodes.count;
                arc.FUN_00A0E350(x);
            }
        }
        else if (arc.IsLoading())
        {
            FxArray<FxFaceGraphNodeGroup> &groups = entries;
            groups.Reserve(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                elementCount = 0;
                arc.FUN_00A0E350(elementCount);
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
        FUN_00A15860(version < 1);
        FUN_00A161B0(version < 1);
    }
}

// FUNCTION: 0x00A166D0
FxClass *FxFaceGraph::vf00()
{
    FxClass *type = DAT_00C4BDC4;
    if (!type)
        DAT_00C4BDC4 = type = CreateFxFaceGraphClass();
    return type;
}

// FUNCTION: 0x00A166F0
void FxFaceGraph::vf04()
{
    FxClass *type = DAT_00C4BDC4;
    if (!type)
        DAT_00C4BDC4 = type = CreateFxFaceGraphClass();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A16710
FxFaceGraph::~FxFaceGraph()
{
    FUN_00A163A0();
    if (hash)
    {
        delete hash;
        hash = 0;
    }
}

// FUNCTION: 0x00A167E0 OC3Ent::Face::FxFaceGraph::`scalar deleting destructor'

inline __declspec(noinline) bool FxFaceGraphNodeHash::Find(const char *text, FxFaceGraphNode *&out)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = text[i] + hash * 33;
    FxArray<FxFaceGraphNodeHashEntry> *bucket = &buckets[hash & 0x7ff];
    FxFaceGraphNodeHashEntry *entry = bucket->data;
    FxFaceGraphNodeHashEntry *end = entry + bucket->count;
    for (; entry != end; ++entry)
    {
        if (::FUN_00A08DE0(entry->name, text))
        {
            ++hits;
            out = entry->node;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A15860
void FxFaceGraph::FUN_00A15860(bool clear)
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
                node->links.data[j].FUN_00A12EB0(found);
                if (found)
                    found->nodes.PushBack(node);
            }
        }
        j = 0;
    }
}

} // namespace Face
} // namespace OC3Ent
