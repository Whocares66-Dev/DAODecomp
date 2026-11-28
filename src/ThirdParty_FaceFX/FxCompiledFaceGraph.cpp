#include "OC3Ent/Face/FxClass.h"
#include <intrin.h>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArray.h"

template <> __forceinline OC3Ent::Face::FxArray<float>::~FxArray();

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

template <> inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray()
{
    Clear();
}

template <> __forceinline FxArray<float>::~FxArray()
{
    FxFree(data, capacity * sizeof(float));
    data = 0;
    count = 0;
    capacity = 0;
}

extern void (*DAT_00C1C080)(FxCompiledFaceGraph *);

bool FUN_00A08DE0(FxString &key, const char *text);

extern float DAT_00B57C5C[];

static __forceinline FxChannelNodeState &stateAt(FxChannelBank *bank, unsigned int index)
{
    return bank->entries[index];
}

static __forceinline bool nearZero(float x)
{
    float d = (float)(x - 0.0);
    return d < 1.1920928955078125e-07f && d > -1.1920928955078125e-07f;
}

static __forceinline float applyLinkFn(FxCompiledFaceGraphLink *link, float x)
{
    float r;
    switch (link->linkFnType)
    {
    case 1:
        if (link->params.count == 2)
            return x * link->params.data[0] + link->params.data[1];
        else if (link->params.count == 1)
            return link->params.data[0] * x;
        else
            return x;
    case 9:
        if (link->params.count > 0)
            return *link->params.data;
        else
            return 0.0f;
    case 5:
        return -x;
    case 6:
        if (!nearZero(x))
            return 1.0f / x;
        else
            return 0.0f;
    case 10:
        if (link->params.count == 4)
        {
            float *p = link->params.data;
            if ((p[3] > 0.0f && p[1] < x) || (p[3] <= 0.0f && x < p[1]))
                return (p[2] - p[1] * p[0]) + p[0] * x;
            else
                return p[2];
        }
        else if (link->params.count == 1)
        {
            if (x > 0.0f)
                return x * link->params.data[0];
            else
                return 0.0f;
        }
        else
        {
            return x;
        }
    case 7:
        return (float)(x <= 1.0f ? 1.0 : 1.0 / x);
    case 8:
        if (link->params.count > 0)
            return *link->params.data;
        else
            return 1.0f;
    case 3:
        if (link->params.count == 1)
            return x * x * x * link->params.data[0];
        else
            return x * x * x;
    case 2:
        if (link->params.count == 1)
        {
            float sign = x < 0.0f ? -1.0f : 1.0f;
            return x * x * sign * link->params.data[0];
        }
        else
        {
            float sign = x < 0.0f ? -1.0f : 1.0f;
            return x * x * sign;
        }
    case 4:
        if (0.0f == x)
        {
            return 0.0f;
        }
        else if (link->params.count == 1)
        {
            r = x < 0.0f ? -1.0f : 1.0f;
            float magnitude = (float)fabs(x);
            float root = (float)sqrt(magnitude);
            return root * r * link->params.data[0];
        }
        else
        {
            r = x < 0.0f ? -1.0f : 1.0f;
            float magnitude = (float)fabs(x);
            float root = (float)sqrt(magnitude);
            return root * r;
        }
    case 0:
        return 0.0;
    default:
        return 0.0f;
    }
}

static __forceinline float smoothHermite(float from, float to, float t)
{
    float z = 0.0f;
    float u = t <= 1.0f ? t : 1.0f;
    t = u >= z ? u : z;
    return ((from * 2.0 - to * 2.0) * t + (to * 3.0 - from * 3.0)) * t * t + from;
}

extern const FxCompiledNodeType DAT_00B57BF0[9];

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
    ptrdiff_t cursor = reinterpret_cast<ptrdiff_t>(DAT_00B57BF0) + offsetof(FxCompiledNodeType, name);
    const ptrdiff_t end = cursor + sizeof(DAT_00B57BF0);
    do
    {
        if (name.FUN_00A08FE0(*reinterpret_cast<const char *const *>(cursor)))
            return DAT_00B57BF0[index].type;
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

// FUNCTION: 0x00A19B60
void FxCompiledFaceGraph::Update(float time, FxChannelBank *states, bool *updated)
{
    unsigned int total = nodes.count;
    for (unsigned int i = 0; i < total; ++i)
    {
        unsigned int idx = i;
        FxCompiledFaceGraphNode &node = nodes.data[i];
        if (stateAt(states, idx).mode != 3)
        {
            if (!stateAt(states, idx).started)
            {
                stateAt(states, idx).startTime = time;
                stateAt(states, idx).started = true;
            }
            float t;
            if (nearZero(stateAt(states, idx).rate))
            {
                stateAt(states, idx).currentValue = stateAt(states, idx).toValue;
                if (time - stateAt(states, idx).startTime > 0 && stateAt(states, idx).nextMode != -1)
                {
                    stateAt(states, idx).startTime = time;
                    stateAt(states, idx).started = true;
                    stateAt(states, idx).fromValue =
                        (stateAt(states, idx).nextMode == 3 || stateAt(states, idx).nextMode == 4 ||
                         stateAt(states, idx).nextMode == 5)
                            ? stateAt(states, idx).startValue
                            : stateAt(states, idx).toValue;
                    stateAt(states, idx).toValue = stateAt(states, idx).nextValue;
                    stateAt(states, idx).rate = stateAt(states, idx).nextRate;
                    stateAt(states, idx).nextValue = 0;
                    stateAt(states, idx).mode = FUN_00A0B7E0(stateAt(states, idx).nextMode);
                }
            }
            else
            {
                t = (time - stateAt(states, idx).startTime) * stateAt(states, idx).rate;
                if (stateAt(states, idx).nextMode != -1 && t >= 1.0)
                {
                    stateAt(states, idx).startTime = time;
                    stateAt(states, idx).started = true;
                    stateAt(states, idx).fromValue =
                        (stateAt(states, idx).nextMode == 3 || stateAt(states, idx).nextMode == 4 ||
                         stateAt(states, idx).nextMode == 5)
                            ? stateAt(states, idx).startValue
                            : stateAt(states, idx).toValue;
                    stateAt(states, idx).toValue = stateAt(states, idx).nextValue;
                    stateAt(states, idx).rate = stateAt(states, idx).nextRate;
                    stateAt(states, idx).nextValue = 0;
                    stateAt(states, idx).mode = FUN_00A0B7E0(stateAt(states, idx).nextMode);
                    t = 0;
                }
                stateAt(states, idx).currentValue =
                    smoothHermite(stateAt(states, idx).fromValue, stateAt(states, idx).toValue, t);
            }
        }
        node.inputOp = stateAt(states, idx).mode;
        node.inputValue = stateAt(states, idx).currentValue;
        int mode = node.inputOp;
        switch (node.nodeType)
        {
        case 1: {
            node.finalValue = 0;
            if (node.links.count > 0)
            {
                float value = applyLinkFn(&node.links.data[0], nodes.data[node.links.data[0].nodeIndex].finalValue);
                if (*updated)
                    node.finalValue = value - stateAt(states, idx).outputValue;
                stateAt(states, idx).outputValue = value;
            }
            break;
        }
        case 2: {
            float value = time;
            switch (mode)
            {
            case 0:
                value = time + node.inputValue;
                break;
            case 1:
                value = time * node.inputValue;
                break;
            case 2:
                value = node.inputValue;
                break;
            }
            node.inputValue = 0;
            node.finalValue = value;
            break;
        }
        default: {
            float value = 0.0f;
            if (node.links.count)
                value = DAT_00B57C5C[node.operation];
            float attenuation = 0.0f;
            if (node.links.count > 0)
            {
                FxCompiledFaceGraphNode *sources = nodes.data;
                FxCompiledFaceGraphLink *link = node.links.data;
                unsigned int remaining = node.links.count;
                do
                {
                    FxCompiledFaceGraphNode &source = sources[link->nodeIndex];
                    if (link->linkFnType != 9)
                    {
                        float x = applyLinkFn(link, source.finalValue);
                        switch (node.operation)
                        {
                        case 0:
                            value = x + value;
                            break;
                        case 1:
                            value = x * value;
                            break;
                        }
                    }
                    else
                    {
                        float a = source.oneOverNodeMax * source.finalValue;
                        float b = -source.finalValue * source.oneOverNodeMin;
                        float weight = a >= b ? a : b;
                        float sum = *link->params.data * weight + attenuation;
                        attenuation = 1.0f <= sum ? 1.0f : sum;
                    }
                    ++link;
                } while (--remaining);
            }
            value = node.trackValue + value;
            node.trackValue = 0;
            switch (node.inputOp)
            {
            case 0:
                value = node.inputValue + value;
                break;
            case 1:
                value = node.inputValue * value;
                break;
            case 2:
                value = node.inputValue;
                break;
            }
            node.inputValue = 0;
            value = (1 - attenuation) * value;
            float upper = value <= node.nodeMax ? value : node.nodeMax;
            float clamped = upper >= node.nodeMin ? upper : node.nodeMin;
            node.finalValue = clamped;
            stateAt(states, idx).startValue = clamped;
            break;
        }
        }
        stateAt(states, idx).startValue = node.finalValue;
    }
    *updated = true;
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
                    item->key.FUN_00A08E60(ar)->FUN_00A0E350(item->value);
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
                entry.key.FUN_00A08E60(ar)->FUN_00A0E350(entry.value);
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
void FxCompiledFaceGraphHash::FUN_00A1B690()
{
    FxCompiledHashBucket *current = buckets;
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
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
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
      trackValue(0.0f), inputValue(0.0f), finalValue(0.0f), operation(-1), inputOp(-1), unk2C(0), links(0),
      properties(0)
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
FxCompiledFaceGraphHash::~FxCompiledFaceGraphHash()
{
    FUN_00A1B690();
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
    DAT_00C1C080(this);
    hash.FUN_00A1B690();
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

} // namespace Face
} // namespace OC3Ent
