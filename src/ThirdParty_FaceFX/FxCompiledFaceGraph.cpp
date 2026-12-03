#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxClass.h"
#include <intrin.h>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArray.h"

#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include <new>
#include <math.h>
#include <string.h>

bool FUN_00A08DE0(OC3Ent::Face::FxString &value, const char *text);

namespace OC3Ent
{
namespace Face
{

template <> __forceinline FxArray<FxFaceGraphNode *>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

template <class T> static __forceinline void ReserveWordArray(FxArray<T> &array, unsigned length)
{
    if (length > array.capacity)
    {
        struct
        {
            T *storage;
            unsigned copied;
        } copy;
        T *&storage = copy.storage;
        if (!length)
            storage = 0;
        else
            storage = static_cast<T *>(FxAlloc(length * sizeof(*storage)));
        unsigned &i = copy.copied;
        i = 0;
        for (; i < array.count; ++i)
        {
            T *destination = storage + i;
            if (destination)
                *destination = array.data[i];
        }
        T *oldData = array.data;
        array.data = storage;
        unsigned oldCapacity = array.capacity;
        array.capacity = length;
        _ReadWriteBarrier();
        array.count = i;
        FxFree(oldData, oldCapacity * sizeof(*storage));
    }
}
template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::Reserve(unsigned length)
{
    ReserveWordArray(*this, length);
}

template <> inline __declspec(noinline) void FxArray<FxFaceGraphNode *>::PushBack(FxFaceGraphNode *const &value)
{
    FxPushBackPointer(*this, value);
}

extern FxClass *g_fxFaceGraphNodeClass;
static __forceinline FxClass *GetNodeClass()
{
    if (!g_fxFaceGraphNodeClass)
        g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc();
    return g_fxFaceGraphNodeClass;
}

// The compiled graph's host hooks (destroy, before and after compiling): empty unless the host installs its own; the
// exe folds the empty bodies into 0x005BDCF0.
static void __cdecl IgnoreCompiledFaceGraph(FxCompiledFaceGraph *)
{
}
static void __cdecl IgnoreFaceGraphCompile(FxCompiledFaceGraph *, FxFaceGraph *)
{
}
void (*g_fxCompiledFaceGraphCallback)(FxCompiledFaceGraph *) = IgnoreCompiledFaceGraph;
void(__cdecl *PTR_NoOp_00C1C084)(FxCompiledFaceGraph *, FxFaceGraph *) = IgnoreFaceGraphCompile;
void(__cdecl *PTR_NoOp_00C1C088)(FxCompiledFaceGraph *, FxFaceGraph *) = IgnoreFaceGraphCompile;

template <> inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray()
{
}

template <> __forceinline FxArray<float>::~FxArray()
{
    FxFree(data, capacity * sizeof(float));
    data = 0;
    count = 0;
    capacity = 0;
}

bool FUN_00A08DE0(FxString &key, const char *text);

extern const FxCompiledNodeType g_fxCompiledNodeTypes[9];

FxArchive &FUN_00A118E0(FxArchive &, FxArray<float> &);

// FUNCTION: 0x00A09440
void __fastcall InitializeCompiledHashBucket(FxCompiledHashBucket *bucket)
{
    bucket->data = 0;
    bucket->capacity = 0;
    bucket->count = 0;
}

// FUNCTION: 0x00A19AC0
int FxCompiledFaceGraphNode::GetCompiledNodeType(FxFaceGraphNode *node)
{
    const FxName &name = node->vf00()->GetName();
    int index = 0;
    ptrdiff_t cursor = reinterpret_cast<ptrdiff_t>(g_fxCompiledNodeTypes) + offsetof(FxCompiledNodeType, name);
    const ptrdiff_t end = cursor + sizeof(g_fxCompiledNodeTypes);
    do
    {
        if (name.FUN_00A08FE0(*reinterpret_cast<const char *const *>(cursor)))
            return g_fxCompiledNodeTypes[index].type;
        cursor += sizeof(FxCompiledNodeType);
        ++index;
    } while (cursor < end);
    return -1;
}

// FUNCTION: 0x00A19B20
unsigned int FxCompiledFaceGraphHash::CountNonEmpty() const
{
    unsigned int used = 0;
    for (unsigned int i = 0; i < 2048; ++i)
        if (buckets[i].count)
            ++used;
    return used;
}

// FUNCTION: 0x00A1A880
FxArchive &FUN_00A1A880(FxArchive &archive, FxCompiledFaceGraphLink &link)
{
    unsigned int count = link.linkFnType;
    FUN_00A118E0(archive.FUN_00A0E350(link.nodeIndex).FUN_00A0E350(count), link.params);
    link.linkFnType = count;
    if (count == 0)
    {
        FxArray<float> *params = &link.params;
        float *data = params->data;
        params->data = 0;
        _ReadWriteBarrier();
        unsigned capacity = params->capacity;
        params->capacity = 0;
        params->count = 0;
        FxFree(data, capacity * sizeof(*data));
    }
    return archive;
}

// FUNCTION: 0x00A1A8F0
void FxCompiledFaceGraphLink::Clear()
{
    FxFree(params.data, params.capacity * sizeof(float));
    params.data = 0;
    params.count = 0;
    params.capacity = 0;
}

// FUNCTION: 0x00A1A920
bool FxCompiledFaceGraphHash::FUN_00A1A920(const char *text, unsigned int &out)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = text[i] + hash * 33;
    FxCompiledHashBucket *bucket = &buckets[hash & 0x7ff];
    FxCompiledHashEntry *entry = bucket->data;
    FxCompiledHashEntry *end = entry + bucket->count;
    for (; entry != end; ++entry)
    {
        if (FUN_00A08DE0(entry->key, text))
        {
            ++unkC;
            out = entry->value;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A1A9C0
bool FxCompiledFaceGraphHash::FUN_00A1A9C0(const char *text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxCompiledHashBucket *bucket = &buckets[hash & 0x7ff];
    FxCompiledHashEntry *entry = bucket->data;
    FxCompiledHashEntry *end = entry + bucket->count;
    for (; entry != end; ++entry)
    {
        if (FUN_00A08DE0(entry->key, text))
        {
            ++unkC;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A1AA50
void FUN_00A1AA50(FxCompiledFaceGraphLink *destination, const FxCompiledFaceGraphLink *source)
{
    new (destination) FxCompiledFaceGraphLink(*source);
}

// FUNCTION: 0x00A1AAB0
void FUN_00A1AAB0(FxCompiledFaceGraphLink *storage)
{
    new (storage) FxCompiledFaceGraphLink;
}

// FUNCTION: 0x00A1AB50
int FxCompiledFaceGraph::FUN_00A1AB50(FxName &name)
{
    unsigned int index = static_cast<unsigned int>(-1);
    hash.FUN_00A1A920(name.GetCString(), index);
    return static_cast<int>(index);
}

// FUNCTION: 0x00A1AB80
void FUN_00A1AB80(FxCompiledFaceGraphLink *first, FxCompiledFaceGraphLink *end)
{
    if (first != end)
    {
        do
        {
            if (first)
                first->~FxCompiledFaceGraphLink();
            ++first;
        } while (first != end);
    }
}

// FUNCTION: 0x00A1AF90
FxArchive &FxCompiledFaceGraphHash::Serialize(FxArchive &archive)
{
    FxArchive *ar = &archive;
    unsigned int count = 0;
    if (ar->mode == 4 || ar->mode == 2 || ar->mode == 3)
        count = CountNonEmpty();
    ar->FUN_00A0E350(count);

    unsigned int i;
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving)
    {
        for (i = 0; i < 2048; ++i)
        {
            if (buckets[i].count)
            {
                ar->FUN_00A0E350(i);
                FxCompiledHashBucket &bucket = buckets[i];
                unsigned int length = bucket.count;
                ar->FUN_00A0E350(length);
                FxCompiledHashEntry *item = bucket.data;
                FxCompiledHashEntry *end = item + bucket.count;
                for (; item != end; ++item)
                    item->key.Serialize(ar)->FUN_00A0E350(item->value);
            }
        }
    }
    if (!saving && (ar->mode == 0 || ar->mode == 1))
    {
        for (i = 0; i < count; ++i)
        {
            unsigned int index = 0;
            ar->FUN_00A0E350(index);
            unsigned int length = 0;
            ar->FUN_00A0E350(length);
            for (unsigned int j = 0; j < length; ++j)
            {
                FxCompiledHashEntry entry;
                entry.key.Serialize(ar)->FUN_00A0E350(entry.value);
                // The archive uses the same array append routine for this bucket
                // layout.
                reinterpret_cast<FxArray<FxCompiledHashEntry> &>(buckets[index]).PushBack(entry);
            }
        }
    }
    if (ar->mode == 0 || ar->mode == 1)
    {
        unk0 = 0;
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    return *ar;
}

// FUNCTION: 0x00A1B4A0
FxCompiledFaceGraphNode::~FxCompiledFaceGraphNode()
{
}

// FUNCTION: 0x00A1B540
void FxCompiledFaceGraph::FUN_00A1B540(FxFaceGraphNode *node, FxArray<FxFaceGraphNode *> *array,
                                       FxCompiledFaceGraphHash *hash)
{
    FxFaceGraphNode *current = node;
    FxName *name = &current->name;
    if (!hash->FUN_00A1A9C0(name->GetAsString().c_str()))
    {
        unsigned count = current->links.count;
        if (count > 0)
        {
            __assume(count > 0);
            for (unsigned i = 0; i < count; ++i)
            {
                FUN_00A1B540(current->links.data[i].unkC, array, hash);
            }
            array->PushBack(node);
            unsigned &index = reinterpret_cast<unsigned &>(node);
            index = array->count - 1;
            hash->FUN_00A16010(name->GetAsString().c_str(), index);
        }
        else
        {
            array->PushBack(node);
            unsigned &index = reinterpret_cast<unsigned &>(node);
            index = array->count - 1;
            hash->FUN_00A16010(name->GetAsString().c_str(), index);
        }
    }
}

// FUNCTION: 0x00A1B690
void FxHashTable::Clear()
{
    FxCompiledFaceGraphHash *self = static_cast<FxCompiledFaceGraphHash *>(this);
    FxCompiledHashBucket *current = self->buckets;
    unsigned int *bucketCount = &current->count;
    int remaining = 0x800;
    do
    {
        FxCompiledHashBucket *bucket = reinterpret_cast<FxCompiledHashBucket *>(bucketCount - 2);
        volatile FxCompiledHashBucket *fields = bucket;
        FxCompiledHashEntry *entries = fields->data;
        fields->data = 0;
        unsigned int capacity = fields->capacity;
        fields->capacity = 0;
        unsigned int count = fields->count;
        fields->count = 0;
        FxCompiledHashEntry *end = entries + count;
        for (FxCompiledHashEntry *entry = entries; entry != end; ++entry)
        {
            if (entry)
                entry->key.~FxString();
        }
        FxFree(entries, capacity * sizeof(FxCompiledHashEntry));
        bucketCount += 3;
    } while (--remaining);
    self->unk0 = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkC = 0;
}

// FUNCTION: 0x00A1B720
FxCompiledFaceGraphNode::FxCompiledFaceGraphNode(const FxCompiledFaceGraphNode &other)
    : nodeType(other.nodeType), name(other.name), nodeMin(other.nodeMin), oneOverNodeMin(other.oneOverNodeMin),
      nodeMax(other.nodeMax), oneOverNodeMax(other.oneOverNodeMax), trackValue(other.trackValue),
      inputValue(other.inputValue), finalValue(other.finalValue), operation(other.operation), inputOp(other.inputOp),
      unk2C(other.unk2C), links(other.links), properties(other.properties)
{
}

// FUNCTION: 0x00A1B7E0
FxCompiledFaceGraphNode::FxCompiledFaceGraphNode()
    : nodeType(-1), name(FxName::NullName), nodeMin(0.0f), oneOverNodeMin(0.0f), nodeMax(0.0f), oneOverNodeMax(0.0f),
      trackValue(0.0f), inputValue(0.0f), finalValue(0.0f), operation(-1), inputOp(-1), unk2C(0), links(), properties(0)
{
}

// FUNCTION: 0x00A1B870
FxArchive &FUN_00A1B870(FxArchive &archive, FxCompiledFaceGraphNode &node)
{
    unsigned int type = node.nodeType;
    unsigned int operation = node.operation;
    node.properties.Serialize(node.links.Serialize((archive.FUN_00A0E350(type) << node.name)
                                                       .FUN_00A0E3C0(node.nodeMin)
                                                       .FUN_00A0E3C0(node.oneOverNodeMin)
                                                       .FUN_00A0E3C0(node.nodeMax)
                                                       .FUN_00A0E3C0(node.oneOverNodeMax)
                                                       .FUN_00A0E350(operation)));
    node.nodeType = type;
    node.operation = operation;
    return archive;
}

// FUNCTION: 0x00A1B900
inline FxCompiledFaceGraphHash::~FxCompiledFaceGraphHash()
{
    Clear();
}

// FUNCTION: 0x00A1B970
void FUN_00A1B970(FxCompiledFaceGraphNode *destination, const FxCompiledFaceGraphNode &source)
{
    new (destination) FxCompiledFaceGraphNode(source);
}

// FUNCTION: 0x00A1B9C0
void FUN_00A1B9C0(FxCompiledFaceGraphNode *storage)
{
    new (storage) FxCompiledFaceGraphNode;
}

// FUNCTION: 0x00A1BE00
void __fastcall FUN_00A1BE00(FxArray<FxCompiledFaceGraphNode> *nodes)
{
    nodes->~FxArray();
}

// FUNCTION: 0x00A1BE10
FxCompiledFaceGraph::FxCompiledFaceGraph()
{
}

// FUNCTION: 0x00A1C2E0
FxArchive &operator<<(FxArchive &arc, FxCompiledFaceGraph &graph)
{
    arc.FUN_00A0F520("FxCompiledFaceGraph", 1, 0);
    FxArchive &result = graph.nodes.Serialize(arc);
    graph.hash.Serialize(result);
    return arc;
}

// FUNCTION: 0x00A1C310
FxCompiledFaceGraph::~FxCompiledFaceGraph()
{
    g_fxCompiledFaceGraphCallback(this);
    hash.Clear();
    FxCompiledFaceGraphNode *storage = static_cast<FxCompiledFaceGraphNode *volatile &>(nodes.data);
    static_cast<FxCompiledFaceGraphNode *volatile &>(nodes.data) = 0;
    unsigned capacity = static_cast<volatile unsigned &>(nodes.capacity);
    static_cast<volatile unsigned &>(nodes.capacity) = 0;
    unsigned count = static_cast<volatile unsigned &>(nodes.count);
    FxArray<FxCompiledFaceGraphNode> pending(storage, capacity, count);
    nodes.count = 0;
}

// FUNCTION: 0x00A1B290
FxCompiledFaceGraphNode::FxCompiledFaceGraphNode(FxFaceGraphNode *src, void *owner)
{
    nodeType = GetCompiledNodeType(src);
    name = src->name;
    float t = src->unk10;
    nodeMin = t;
    oneOverNodeMin = (t > 0.0f || t < 0.0f) ? 1.0f / t : 1.0f;
    t = src->unk14;
    nodeMax = t;
    oneOverNodeMax = (t > 0.0f || t < 0.0f) ? 1.0f / t : 1.0f;
    trackValue = inputValue = finalValue = 0.0f;
    unsigned value = src->unk18;
    operation = value;
    inputOp = 3;
    unk2C = 0;
    unsigned count = src->GetNumUserProperties();
    properties.Reserve(count);
    for (unsigned i = 0; i < count; ++i)
        properties.PushBack(src->FUN_00A14000(i));
    count = src->links.count;
    links.Reserve(count);
    for (unsigned i = 0; i < count; ++i)
    {
        FxFaceGraphNodeLink &s = src->links.data[i];
        FxName n(s.nameA.GetCString());
        unsigned v = s.unk14;
        unsigned index = ~0u;
        static_cast<FxCompiledFaceGraph *>(owner)->hash.FUN_00A1A920(n.GetCString(), index);
        links.PushBack(FxCompiledFaceGraphLink(index, v, s.list));
    }
}

static __forceinline FxString &NodeGetNameAsString(FxNamedObject *obj)
{
    return obj->name.GetAsString();
}

// Compiles a face graph into topologically ordered compiled nodes and a name hash table.
// FUNCTION: 0x00A1BE80
void FxCompiledFaceGraph::FUN_00A1BE80(FxFaceGraph *graph)
{
    PTR_NoOp_00C1C084(this, graph);
    hash.Clear();
    {
        FxArray<FxCompiledFaceGraphNode> old;
        FxSwap(old.data, nodes.data);
        FxSwap(old.capacity, nodes.capacity);
        FxSwap(old.count, nodes.count);
    }
    {
        unsigned int numNodes = graph->nodes.count;
        FxArray<FxFaceGraphNode *> roots;
        roots.Reserve(numNodes);

        FxClass *beginKey = GetNodeClass();
        FxFaceGraphNode **begin;
        if (beginKey != GetNodeClass())
        {
            int idx = graph->FUN_00A15690(beginKey);
            if (idx != -1)
                begin = graph->entries.data[idx].nodes.data;
            else
                begin = graph->nodes.data + graph->nodes.count;
        }
        else
        {
            begin = graph->nodes.data;
        }

        FxClass *endKey = GetNodeClass();
        FxFaceGraphNode **end;
        if (endKey != GetNodeClass())
        {
            int idx = graph->FUN_00A15690(endKey);
            if (idx != -1)
            {
                FxArray<FxFaceGraphNode *> &groupNodes = graph->entries.data[idx].nodes;
                end = groupNodes.data + groupNodes.count;
            }
            else
            {
                end = graph->nodes.data + graph->nodes.count;
            }
        }
        else
        {
            end = graph->nodes.data + graph->nodes.count;
        }

        for (; begin != end; ++begin)
        {
            if ((*begin)->nodes.count == 0)
            {
                FxFaceGraphNode *node = *begin;
                roots.PushBack(node);
            }
        }

        nodes.Reserve(numNodes);

        for (unsigned int i = 0; i < roots.count; ++i)
        {
            if (roots.data[i]->links.count == 0)
            {
                nodes.PushBack(FxCompiledFaceGraphNode(roots.data[i], this));
                unsigned index;
                const unsigned found = ~0u;
                index = nodes.Length() + found;
                FxFaceGraphNode *entry = roots.data[i];
                hash.FUN_00A16010(entry->name.GetAsString().c_str(), index);
            }
        }

        for (numNodes = 0; numNodes < roots.count; ++numNodes)
        {
            FxArray<FxFaceGraphNode *> ordered;
            FxCompiledFaceGraphHash seen;
            FUN_00A1B540(roots.data[numNodes], &ordered, &seen);
            unsigned int orderedCount = ordered.count;
            for (unsigned int j = 0; j < orderedCount; ++j)
            {
                FxName &name = ordered[j]->name;
                unsigned index = ~0u;
                hash.FUN_00A1A920(name.GetCString(), index);
                const unsigned found = index;
                if (found == static_cast<unsigned int>(-1))
                {
                    nodes.PushBack(FxCompiledFaceGraphNode(ordered.data[j], this));
                    index = nodes.Length() + found;
                    hash.FUN_00A16010(NodeGetNameAsString(ordered[j]).c_str(), index);
                }
            }
        }

        PTR_NoOp_00C1C088(this, graph);
    }
}

} // namespace Face
} // namespace OC3Ent
