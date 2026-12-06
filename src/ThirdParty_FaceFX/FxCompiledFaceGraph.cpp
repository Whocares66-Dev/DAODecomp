#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxClass.h"
#include <intrin.h>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include <new>
#include <math.h>
#include <string.h>
#pragma hdrstop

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

extern const FxCompiledNodeType g_fxCompiledNodeTypes[9];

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

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
void FxCompiledHashBucket::PushBack(const FxCompiledHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      *reinterpret_cast<const FxUnknown_00A09060::Entry *>(&entry));
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
template <> __declspec(noalias) void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      *reinterpret_cast<const FxUnknown_00A09060::Entry *>(&entry));
}

// Inserts a string and value into a hash bucket unless it is already present.
// Folded with FxFaceGraphNodeHash::Insert at 0x00A16010.
bool FxCompiledFaceGraphHash::Insert(const char *text, const unsigned int &value)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxCompiledHashBucket &bucket = buckets[hash & 0x7ff];
    FxCompiledHashEntry *p = bucket.data;
    FxCompiledHashEntry *end = p + bucket.count;
    for (;;)
    {
        if (p == end)
        {
            if (bucket.count)
                ++collisions;
            ++count;
            FxString str(text, 0xffffffff);
            FxCompiledHashEntry e(str, value);
            bucket.PushBack(e);
            return true;
        }
        if (p->key == text)
        {
            ++hits;
            return false;
        }
        ++p;
    }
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
        if (name == *reinterpret_cast<const char *const *>(cursor))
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

extern const float g_fxUnitRange[2];

static __forceinline FxChannelNodeState &stateAt(FxArray<FxChannelNodeState> *bank, unsigned int index)
{
    return bank->data[index];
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

// FUNCTION: 0x00A19B60
void FxCompiledFaceGraph::Update(float time, FxArray<FxChannelNodeState> *states, bool *updated)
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
                value = g_fxUnitRange[node.operation];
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

// FUNCTION: 0x00A1A6E0
template <> void FxArray<FxFaceGraphNodeUserProperty>::Reserve(unsigned int n)
{
    if (n > capacity)
    {
        FxArray pending(n);
        while (pending.count < count)
        {
            const FxFaceGraphNodeUserProperty *source = data + pending.count;
            FxFaceGraphNodeUserProperty *destination = pending.data + pending.count;
            new (destination) FxFaceGraphNodeUserProperty(*source);
            ++pending.count;
        }
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
}

// FUNCTION: 0x00A1A7D0
template <>
FxArray<FxFaceGraphNodeUserProperty>::FxArray(const FxArray &other)
    : FxArrayStorage<FxFaceGraphNodeUserProperty>(&other)
{
    while (count < other.count)
    {
        const FxFaceGraphNodeUserProperty *source = other.data + count;
        FxFaceGraphNodeUserProperty *destination = data + count;
        ::new (destination) FxFaceGraphNodeUserProperty(*source);
        ++count;
    }
}

// FUNCTION: 0x00A1A880
FxArchive &FUN_00A1A880(FxArchive &archive, FxCompiledFaceGraphLink &link)
{
    unsigned int count = link.linkFnType;
    FxLinkFnParameters::Serialize(archive.operator<<(link.nodeIndex).operator<<(count), link.params);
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
bool FxCompiledFaceGraphHash::Find(const char *text, unsigned int &out)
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
        if (entry->key == text)
        {
            ++hits;
            out = entry->value;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A1A9C0
bool FxCompiledFaceGraphHash::Contains(const char *text)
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
        if (entry->key == text)
        {
            ++hits;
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

// FUNCTION: 0x00A1AB10
void FUN_00A1AB10(FxArchive::ClassVersion *first, FxArchive::ClassVersion *end)
{
    for (; first != end; ++first)
        if (first)
            first->~ClassVersion();
}

// FUNCTION: 0x00A1AB50
int FxCompiledFaceGraph::FindNodeIndex(FxName &name)
{
    unsigned int index = static_cast<unsigned int>(-1);
    hash.Find(name.GetCString(), index);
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

// FUNCTION: 0x00A1ABD0
template <> void FxArray<FxCompiledFaceGraphLink>::Reserve(unsigned int length)
{
    if (length > capacity)
    {
        typedef FxArrayStorage<FxCompiledFaceGraphLink> Storage;
        Storage replacement(length, Storage::storeImmediately);
        while (replacement.count < count)
        {
            const FxCompiledFaceGraphLink *source = data + replacement.count;
            FxCompiledFaceGraphLink *destination = replacement.data + replacement.count;
            new (destination) FxCompiledFaceGraphLink(*source);
            ++replacement.count;
        }
        FxSwap(data, replacement.data);
        FxSwap(capacity, replacement.capacity);
        FxSwap(count, replacement.count);
    }
}

// FUNCTION: 0x00A1ACD0
template <> void FxArray<FxCompiledFaceGraphLink>::PushBack(const FxCompiledFaceGraphLink &value)
{
    if (count >= capacity)
    {
        unsigned length;
        if (!capacity)
            length = 1;
        else
            length = capacity * 2;
        FxArrayStorage<FxCompiledFaceGraphLink> replacement(length);
        while (replacement.count < count)
        {
            const FxCompiledFaceGraphLink *source = data + replacement.count;
            FxCompiledFaceGraphLink *destination = replacement.data + replacement.count;
            new (destination) FxCompiledFaceGraphLink(*source);
            ++replacement.count;
        }
        FUN_00A1AA50(replacement.data + replacement.count, &value);
        // Keep the capacity reload ahead of the pointer store.
        FxCompiledFaceGraphLink *oldData = data;
        _ReadWriteBarrier();
        data = replacement.data;
        replacement.data = oldData;
        unsigned oldCapacity = capacity;
        capacity = replacement.capacity;
        replacement.capacity = oldCapacity;
        _ReadWriteBarrier();
        unsigned oldCount = count;
        count = replacement.count + 1;
        replacement.count = oldCount;
    }
    else
    {
        FUN_00A1AA50(data + count, &value);
        ++count;
    }
}

// FUNCTION: 0x00A1AE20
template <> FxArchive &FxArray<FxCompiledFaceGraphLink>::Serialize(FxArchive &archive)
{
    if (archive.GetArchiveVersion() < 1700 && archive.IsLoading())
    {
        VersionSlot version;
        version.raw = 0;
        archive.operator<<(version.value);
    }
    unsigned int length = count;
    archive.operator<<(length);
    bool saving = archive.mode == 4 || archive.mode == 2 || archive.mode == 3;
    if (saving)
    {
        for (unsigned i = 0; i < length; ++i)
            FUN_00A1A880(archive, data[i]);
    }
    else
    {
        typedef FxArrayStorage<FxCompiledFaceGraphLink> Storage;
        Storage pending(length, Storage::storeImmediately);
        for (unsigned i = 0; i < length; ++i)
        {
            FUN_00A1AAB0(pending.data + i);
            FUN_00A1A880(archive, pending.data[i]);
        }
        pending.count = length;
        FxSwap(data, pending.data);
        FxSwap(capacity, pending.capacity);
        FxSwap(count, pending.count);
    }
    return archive;
}

// FUNCTION: 0x00A1AF90
FxArchive &FxCompiledFaceGraphHash::Serialize(FxArchive &archive)
{
    FxArchive *ar = &archive;
    unsigned int count = 0;
    if (ar->mode == 4 || ar->mode == 2 || ar->mode == 3)
        count = CountNonEmpty();
    ar->operator<<(count);

    unsigned int i;
    bool saving = ar->mode == 4 || ar->mode == 2 || ar->mode == 3;
    if (saving)
    {
        for (i = 0; i < 2048; ++i)
        {
            if (buckets[i].count)
            {
                ar->operator<<(i);
                FxCompiledHashBucket &bucket = buckets[i];
                unsigned int length = bucket.count;
                ar->operator<<(length);
                FxCompiledHashEntry *item = bucket.data;
                FxCompiledHashEntry *end = item + bucket.count;
                for (; item != end; ++item)
                    item->key.Serialize(ar)->operator<<(item->value);
            }
        }
    }
    if (!saving && (ar->mode == 0 || ar->mode == 1))
    {
        for (i = 0; i < count; ++i)
        {
            unsigned int index = 0;
            ar->operator<<(index);
            unsigned int length = 0;
            ar->operator<<(length);
            for (unsigned int j = 0; j < length; ++j)
            {
                FxCompiledHashEntry entry;
                entry.key.Serialize(ar)->operator<<(entry.value);
                // The archive uses the same array append routine for this bucket
                // layout.
                buckets[index].PushBack(entry);
            }
        }
    }
    if (ar->mode == 0 || ar->mode == 1)
    {
        this->count = 0;
        removed = 0;
        collisions = 0;
        hits = 0;
    }
    return *ar;
}

// FUNCTION: 0x00A1B180
template <>
FxArray<FxCompiledFaceGraphLink>::FxArray(const FxArray &other) : FxArrayStorage<FxCompiledFaceGraphLink>(other.count)
{
    while (count < other.count)
    {
        const FxCompiledFaceGraphLink *source = other.data + count;
        FxCompiledFaceGraphLink *destination = data + count;
        new (destination) FxCompiledFaceGraphLink(*source);
        ++count;
    }
}

// FUNCTION: 0x00A1B250
template <> void FxArray<FxCompiledFaceGraphLink>::Clear()
{
    FUN_00A1AB80(data, data + count);
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A1B290
FxCompiledFaceGraphNode::FxCompiledFaceGraphNode(FxFaceGraphNode *src, void *owner)
{
    nodeType = GetCompiledNodeType(src);
    name = src->name;
    float t = src->minVal;
    nodeMin = t;
    oneOverNodeMin = (t > 0.0f || t < 0.0f) ? 1.0f / t : 1.0f;
    t = src->maxVal;
    nodeMax = t;
    oneOverNodeMax = (t > 0.0f || t < 0.0f) ? 1.0f / t : 1.0f;
    trackValue = inputValue = finalValue = 0.0f;
    unsigned value = src->inputOp;
    operation = value;
    inputOp = 3;
    nodeFlags = 0;
    unsigned count = src->GetNumUserProperties();
    properties.Reserve(count);
    for (unsigned i = 0; i < count; ++i)
        properties.PushBack(src->GetUserProperty(i));
    count = src->links.count;
    links.Reserve(count);
    for (unsigned i = 0; i < count; ++i)
    {
        FxFaceGraphNodeLink &s = src->links.data[i];
        FxName n(s.nameA.GetCString());
        unsigned v = s.linkFnType;
        unsigned index = ~0u;
        static_cast<FxCompiledFaceGraph *>(owner)->hash.Find(n.GetCString(), index);
        links.PushBack(FxCompiledFaceGraphLink(index, v, s.list));
    }
}

// FUNCTION: 0x00A1B4A0
FxCompiledFaceGraphNode::~FxCompiledFaceGraphNode()
{
}

// FUNCTION: 0x00A1B540
void FxCompiledFaceGraph::VisitNode(FxFaceGraphNode *node, FxArray<FxFaceGraphNode *> *array,
                                    FxCompiledFaceGraphHash *hash)
{
    FxFaceGraphNode *current = node;
    FxName *name = &current->name;
    if (!hash->Contains(name->GetAsString().c_str()))
    {
        unsigned count = current->links.count;
        if (count > 0)
        {
            __assume(count > 0);
            for (unsigned i = 0; i < count; ++i)
            {
                VisitNode(current->links.data[i].node, array, hash);
            }
            array->PushBack(node);
            unsigned &index = reinterpret_cast<unsigned &>(node);
            index = array->count - 1;
            hash->Insert(name->GetAsString().c_str(), index);
        }
        else
        {
            array->PushBack(node);
            unsigned &index = reinterpret_cast<unsigned &>(node);
            index = array->count - 1;
            hash->Insert(name->GetAsString().c_str(), index);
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
    self->count = 0;
    self->removed = 0;
    self->collisions = 0;
    self->hits = 0;
}

// FUNCTION: 0x00A1B720
FxCompiledFaceGraphNode::FxCompiledFaceGraphNode(const FxCompiledFaceGraphNode &other)
    : nodeType(other.nodeType), name(other.name), nodeMin(other.nodeMin), oneOverNodeMin(other.oneOverNodeMin),
      nodeMax(other.nodeMax), oneOverNodeMax(other.oneOverNodeMax), trackValue(other.trackValue),
      inputValue(other.inputValue), finalValue(other.finalValue), operation(other.operation), inputOp(other.inputOp),
      nodeFlags(other.nodeFlags), links(other.links), properties(other.properties)
{
}

// FUNCTION: 0x00A1B7E0
FxCompiledFaceGraphNode::FxCompiledFaceGraphNode()
    : nodeType(-1), name(FxName::NullName), nodeMin(0.0f), oneOverNodeMin(0.0f), nodeMax(0.0f), oneOverNodeMax(0.0f),
      trackValue(0.0f), inputValue(0.0f), finalValue(0.0f), operation(-1), inputOp(-1), nodeFlags(0), links(),
      properties(0)
{
}

// FUNCTION: 0x00A1B870
FxArchive &FUN_00A1B870(FxArchive &archive, FxCompiledFaceGraphNode &node)
{
    unsigned int type = node.nodeType;
    unsigned int operation = node.operation;
    node.properties.Serialize(node.links.Serialize((archive.operator<<(type) << node.name)
                                                       .operator<<(node.nodeMin)
                                                       .operator<<(node.oneOverNodeMin)
                                                       .operator<<(node.nodeMax)
                                                       .operator<<(node.oneOverNodeMax)
                                                       .operator<<(operation)));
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

template <> __forceinline FxArray<FxCompiledFaceGraphNode>::FxArray(unsigned int length)
{
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxCompiledFaceGraphNode *>(FxAlloc(length * sizeof(*data)));
    capacity = length;
    count = 0;
}

// FUNCTION: 0x00A1BA10
template <> FxArray<FxCompiledFaceGraphNode>::~FxArray()
{
    FxCompiledFaceGraphNode *node = data;
    FxCompiledFaceGraphNode *end = node + count;
    while (node != end)
    {
        if (node)
            node->~FxCompiledFaceGraphNode();
        ++node;
    }
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A1BA70
template <> void FxArray<FxCompiledFaceGraphNode>::Reserve(unsigned n)
{
    if (n > capacity)
    {
        FxArray temp(n);
        while (temp.count < count)
        {
            const FxCompiledFaceGraphNode *source = data + temp.count;
            FxCompiledFaceGraphNode *destination = temp.data + temp.count;
            new (destination) FxCompiledFaceGraphNode(*source);
            ++temp.count;
        }
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
}

// FUNCTION: 0x00A1BB60
template <> void FxArray<FxCompiledFaceGraphNode>::PushBack(const FxCompiledFaceGraphNode &value)
{
    if (count >= capacity)
    {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.count < count)
        {
            const FxCompiledFaceGraphNode *source = data + temp.count;
            FxCompiledFaceGraphNode *destination = temp.data + temp.count;
            new (destination) FxCompiledFaceGraphNode(*source);
            ++temp.count;
        }
        FUN_00A1B970(temp.data + temp.count, value);
        ++temp.count;
        FxSwap(data, temp.data);
        FxSwap(capacity, temp.capacity);
        FxSwap(count, temp.count);
    }
    else
    {
        FUN_00A1B970(data + count, value);
        ++count;
    }
}

// FUNCTION: 0x00A1BCA0
template <> FxArchive &FxArray<FxCompiledFaceGraphNode>::Serialize(FxArchive &ar)
{
    if (ar.GetArchiveVersion() < 1700 && (ar.mode == 0 || ar.mode == 1))
    {
        VersionSlot version;
        version.raw = 0;
        ar.operator<<(version.value);
    }
    unsigned length = count;
    ar.operator<<(length);
    bool saving = ar.mode == 4 || ar.mode == 2 || ar.mode == 3;
    if (saving)
    {
        for (unsigned i = 0; i < length; ++i)
            FUN_00A1B870(ar, data[i]);
    }
    if (!saving)
    {
        FxArray tmp(length);
        if (length > 0)
        {
            FxCompiledFaceGraphNode *key = tmp.data;
            unsigned i = 0;
            do
            {
                FUN_00A1B9C0(key);
                FUN_00A1B870(ar, *key);
                ++i;
                ++key;
            } while (i < length);
        }
        FxCompiledFaceGraphNode *oldData = data;
        _WriteBarrier();
        data = tmp.data;
        _WriteBarrier();
        tmp.data = oldData;
        FxSwap(capacity, tmp.capacity);
        unsigned oldCount = count;
        count = length;
        tmp.count = oldCount;
    }
    return ar;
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

static __forceinline FxString &NodeGetNameAsString(FxNamedObject *obj)
{
    return obj->name.GetAsString();
}

// Compiles a face graph into topologically ordered compiled nodes and a name hash table.
// FUNCTION: 0x00A1BE80
void FxCompiledFaceGraph::Compile(FxFaceGraph *graph)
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
            int idx = graph->FindNodeTypeIndex(beginKey);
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
            int idx = graph->FindNodeTypeIndex(endKey);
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
                hash.Insert(entry->name.GetAsString().c_str(), index);
            }
        }

        for (numNodes = 0; numNodes < roots.count; ++numNodes)
        {
            FxArray<FxFaceGraphNode *> ordered;
            FxCompiledFaceGraphHash seen;
            VisitNode(roots.data[numNodes], &ordered, &seen);
            unsigned int orderedCount = ordered.count;
            for (unsigned int j = 0; j < orderedCount; ++j)
            {
                FxName &name = ordered[j]->name;
                unsigned index = ~0u;
                hash.Find(name.GetCString(), index);
                const unsigned found = index;
                if (found == static_cast<unsigned int>(-1))
                {
                    nodes.PushBack(FxCompiledFaceGraphNode(ordered.data[j], this));
                    index = nodes.Length() + found;
                    hash.Insert(NodeGetNameAsString(ordered[j]).c_str(), index);
                }
            }
        }

        PTR_NoOp_00C1C088(this, graph);
    }
}

// FUNCTION: 0x00A1C2E0
FxArchive &operator<<(FxArchive &arc, FxCompiledFaceGraph &graph)
{
    arc.SerializeClassVersion("FxCompiledFaceGraph", 1, 0);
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

void FUN_00A1AB10(FxArchive::ClassVersion *first, FxArchive::ClassVersion *end);

// Folded with FxArray<FxArchive::ClassVersion>::~FxArray at 0x00A09450.
FxCompiledHashBucket::~FxCompiledHashBucket()
{
    FUN_00A1AB10(reinterpret_cast<FxArchive::ClassVersion *>(data),
                 reinterpret_cast<FxArchive::ClassVersion *>(data + count));
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

} // namespace Face
} // namespace OC3Ent
