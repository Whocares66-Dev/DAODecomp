#include <intrin.h>
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxString.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

bool FUN_00A08DE0(OC3Ent::Face::FxString& value, const char* text);

namespace OC3Ent {
namespace Face {


extern void (*DAT_00C1C080)(FxCompiledFaceGraph*);

bool FUN_00A08DE0(FxString& key, const char* text);

int FUN_00A0B7E0(unsigned int mode);
extern float DAT_00B57C5C[];

static __forceinline FxChannelNodeState& stateAt(FxChannelBank* bank, unsigned int index) {
    return bank->entries[index];
}

static __forceinline bool nearZero(float x) {
    float d = (float)(x - 0.0);
    return d < 1.1920928955078125e-07f && d > -1.1920928955078125e-07f;
}

static __forceinline float applyLinkFn(FxCompiledFaceGraphLink* link, float x) {
    float r;
    switch (link->linkFnType) {
    case 1:
        if (link->paramsCount == 2)
            return x * link->linkFnParams[0] + link->linkFnParams[1];
        else if (link->paramsCount == 1)
            return link->linkFnParams[0] * x;
        else
            return x;
    case 9:
        if (link->paramsCount > 0)
            return *link->linkFnParams;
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
        if (link->paramsCount == 4) {
            float* p = link->linkFnParams;
            if ((p[3] > 0.0f && p[1] < x) || (p[3] <= 0.0f && x < p[1]))
                return (p[2] - p[1] * p[0]) + p[0] * x;
            else
                return p[2];
        } else if (link->paramsCount == 1) {
            if (x > 0.0f)
                return x * link->linkFnParams[0];
            else
                return 0.0f;
        } else {
            return x;
        }
    case 7:
        return (float)(x <= 1.0f ? 1.0 : 1.0 / x);
    case 8:
        if (link->paramsCount > 0)
            return *link->linkFnParams;
        else
            return 1.0f;
    case 3:
        if (link->paramsCount == 1)
            return x * x * x * link->linkFnParams[0];
        else
            return x * x * x;
    case 2:
        if (link->paramsCount == 1) {
            float sign = x < 0.0f ? -1.0f : 1.0f;
            return x * x * sign * link->linkFnParams[0];
        } else {
            float sign = x < 0.0f ? -1.0f : 1.0f;
            return x * x * sign;
        }
    case 4:
        if (0.0f == x) {
            return 0.0f;
        } else if (link->paramsCount == 1) {
            r = x < 0.0f ? -1.0f : 1.0f;
            float magnitude = (float)fabs(x);
            float root = (float)sqrt(magnitude);
            return root * r * link->linkFnParams[0];
        } else {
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

static __forceinline float smoothHermite(float from, float to, float t) {
    float z = 0.0f;
    float u = t <= 1.0f ? t : 1.0f;
    t = u >= z ? u : z;
    return ((from * 2.0 - to * 2.0) * t + (to * 3.0 - from * 3.0)) * t * t + from;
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
void FxCompiledFaceGraph::Update(float time, FxChannelBank* states, bool* updated) {
    unsigned int total = nodes.count;
    for (unsigned int i = 0; i < total; ++i) {
        unsigned int idx = i;
        FxCompiledFaceGraphNode& node = nodes.data[i];
        if (stateAt(states, idx).mode != 3) {
            if (!stateAt(states, idx).started) {
                stateAt(states, idx).startTime = time;
                stateAt(states, idx).started = true;
            }
            float t;
            if (nearZero(stateAt(states, idx).rate)) {
                stateAt(states, idx).currentValue = stateAt(states, idx).toValue;
                if (time - stateAt(states, idx).startTime > 0 && stateAt(states, idx).nextMode != -1) {
                    stateAt(states, idx).startTime = time;
                    stateAt(states, idx).started = true;
                    stateAt(states, idx).fromValue = (stateAt(states, idx).nextMode == 3 ||
                        stateAt(states, idx).nextMode == 4 || stateAt(states, idx).nextMode == 5)
                        ? stateAt(states, idx).startValue : stateAt(states, idx).toValue;
                    stateAt(states, idx).toValue = stateAt(states, idx).nextValue;
                    stateAt(states, idx).rate = stateAt(states, idx).nextRate;
                    stateAt(states, idx).nextValue = 0;
                    stateAt(states, idx).mode = FUN_00A0B7E0(stateAt(states, idx).nextMode);
                }
            } else {
                t = (time - stateAt(states, idx).startTime) * stateAt(states, idx).rate;
                if (stateAt(states, idx).nextMode != -1 && t >= 1.0) {
                    stateAt(states, idx).startTime = time;
                    stateAt(states, idx).started = true;
                    stateAt(states, idx).fromValue = (stateAt(states, idx).nextMode == 3 ||
                        stateAt(states, idx).nextMode == 4 || stateAt(states, idx).nextMode == 5)
                        ? stateAt(states, idx).startValue : stateAt(states, idx).toValue;
                    stateAt(states, idx).toValue = stateAt(states, idx).nextValue;
                    stateAt(states, idx).rate = stateAt(states, idx).nextRate;
                    stateAt(states, idx).nextValue = 0;
                    stateAt(states, idx).mode = FUN_00A0B7E0(stateAt(states, idx).nextMode);
                    t = 0;
                }
                stateAt(states, idx).currentValue = smoothHermite(stateAt(states, idx).fromValue, stateAt(states, idx).toValue, t);
            }
        }
        node.inputOp = stateAt(states, idx).mode;
        node.inputValue = stateAt(states, idx).currentValue;
        int mode = node.inputOp;
        switch (node.nodeType) {
        case 1: {
            node.finalValue = 0;
            if (node.linksCount > 0) {
                float value = applyLinkFn(&node.links[0], nodes.data[node.links[0].nodeIndex].finalValue);
                if (*updated)
                    node.finalValue = value - stateAt(states, idx).outputValue;
                stateAt(states, idx).outputValue = value;
            }
            break;
        }
        case 2: {
            float value = time;
            switch (mode) {
            case 0: value = time + node.inputValue; break;
            case 1: value = time * node.inputValue; break;
            case 2: value = node.inputValue; break;
            }
            node.inputValue = 0;
            node.finalValue = value;
            break;
        }
        default: {
            float value = 0.0f;
            if (node.linksCount)
                value = DAT_00B57C5C[node.operation];
            float attenuation = 0.0f;
            if (node.linksCount > 0) {
                FxCompiledFaceGraphNode* sources = nodes.data;
                FxCompiledFaceGraphLink* link = node.links;
                unsigned int remaining = node.linksCount;
                do {
                    FxCompiledFaceGraphNode& source = sources[link->nodeIndex];
                    if (link->linkFnType != 9) {
                        float x = applyLinkFn(link, source.finalValue);
                        switch (node.operation) {
                        case 0: value = x + value; break;
                        case 1: value = x * value; break;
                        }
                    } else {
                        float a = source.oneOverNodeMax * source.finalValue;
                        float b = -source.finalValue * source.oneOverNodeMin;
                        float weight = a >= b ? a : b;
                        float sum = *link->linkFnParams * weight + attenuation;
                        attenuation = 1.0f <= sum ? 1.0f : sum;
                    }
                    ++link;
                } while (--remaining);
            }
            value = node.trackValue + value;
            node.trackValue = 0;
            switch (node.inputOp) {
            case 0: value = node.inputValue + value; break;
            case 1: value = node.inputValue * value; break;
            case 2: value = node.inputValue; break;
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

// FUNCTION: 0x00A1A920
bool FxCompiledFaceGraphHash::FUN_00A1A920(const char* text, unsigned int& out)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = text[i] + hash * 33;
    FxCompiledHashBucket* bucket = &buckets[hash & 0x7ff];
    FxCompiledHashEntry* entry = bucket->data;
    FxCompiledHashEntry* end = entry + bucket->count;
    for (; entry != end; ++entry) {
        if (FUN_00A08DE0(entry->key, text)) {
            ++unkC;
            out = entry->value;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A1A9C0
bool FxCompiledFaceGraphHash::FUN_00A1A9C0(const char* text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxCompiledHashBucket* bucket = &buckets[hash & 0x7ff];
    FxCompiledHashEntry* entry = bucket->data;
    FxCompiledHashEntry* end = entry + bucket->count;
    for (; entry != end; ++entry) {
        if (FUN_00A08DE0(entry->key, text)) {
            ++unkC;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00A1B690
void FxCompiledFaceGraphHash::FUN_00A1B690()
{
    FxCompiledHashBucket* current = buckets;
    unsigned int* bucketCount = &current->count;
    int remaining = 0x800;
    do {
        FxCompiledHashBucket* bucket = reinterpret_cast<FxCompiledHashBucket*>(bucketCount - 2);
        volatile FxCompiledHashBucket* fields = bucket;
        FxCompiledHashEntry* entries = fields->data;
        fields->data = 0;
        unsigned int capacity = fields->capacity;
        fields->capacity = 0;
        unsigned int count = fields->count;
        fields->count = 0;
        FxCompiledHashEntry* end = entries + count;
        for (FxCompiledHashEntry* entry = entries; entry != end; ++entry) {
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

// FUNCTION: 0x00A1B900
FxCompiledFaceGraphHash::~FxCompiledFaceGraphHash()
{
    FUN_00A1B690();
}

// FUNCTION: 0x00A1BE10
FxCompiledFaceGraph::FxCompiledFaceGraph()
{
}

// FUNCTION: 0x00A1C2E0
FxArchive& operator<<(FxArchive& arc, FxCompiledFaceGraph& graph)
{
    arc.FUN_00A0F520("FxCompiledFaceGraph", 1, 0);
    FxArchive& result = graph.nodes.Serialize(arc);
    graph.hash.Serialize(result);
    return arc;
}

}
}
