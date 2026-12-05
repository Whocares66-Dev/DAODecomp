#pragma once
// OC3Ent::Face::FxCompiledFaceGraph: 0x601C bytes (embedded in FxActor at
// +0x3C). Proven by 0x00A1BE80 (Compile), 0x00A19B60 (Update), and 0x00A1C310
// (~FxCompiledFaceGraph).
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxHashTable.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxName.h"

namespace OC3Ent
{
namespace Face
{

class FxArchive;
class FxFaceGraph;
class FxFaceGraphNode;

struct FxCompiledFaceGraphLink
{
    __forceinline FxCompiledFaceGraphLink(unsigned index, int type, const FxArray<float> &values)
        : nodeIndex(index), linkFnType(type), params(values)
    {
    }
    __forceinline FxCompiledFaceGraphLink() : nodeIndex(~0u), linkFnType(-1), params(0)
    {
    }
    __forceinline FxCompiledFaceGraphLink(const FxCompiledFaceGraphLink &other)
        : nodeIndex(other.nodeIndex), linkFnType(other.linkFnType), params(other.params)
    {
    }
    void Clear(); // 0x00A1A8F0

    unsigned int nodeIndex; // +0x00
    int linkFnType;         // +0x04
    FxArray<float> params;  // +0x08
};

void FUN_00A1AB80(FxCompiledFaceGraphLink *first, FxCompiledFaceGraphLink *end);

// Array storage owns the constructed links during copy construction and growth.
template <> struct FxArrayStorage<FxCompiledFaceGraphLink> : public FxArrayFields<FxCompiledFaceGraphLink>
{
    __forceinline FxArrayStorage()
    {
    }

    explicit __forceinline FxArrayStorage(unsigned length)
    {
        FxCompiledFaceGraphLink *buffer;
        if (length == 0)
            buffer = 0;
        else
            buffer = static_cast<FxCompiledFaceGraphLink *>(FxAlloc(length * sizeof(*data)));
        data = buffer;
        capacity = length;
        count = 0;
    }

    enum StoreMode
    {
        storeImmediately
    };

    __forceinline FxArrayStorage(unsigned length, StoreMode)
    {
        if (length == 0)
            data = 0;
        else
            data = static_cast<FxCompiledFaceGraphLink *>(FxAlloc(length * sizeof(*data)));
        capacity = length;
        count = 0;
    }

    __forceinline ~FxArrayStorage()
    {
        FUN_00A1AB80(data, data + count);
        FxFree(data, capacity * sizeof(*data));
        data = 0;
        count = 0;
        capacity = 0;
    }
};

template <> __forceinline FxArray<FxCompiledFaceGraphLink>::~FxArray()
{
}

typedef char FxCompiledFaceGraphLink_size[sizeof(FxCompiledFaceGraphLink) == 0x14 ? 1 : -1];
typedef char FxCompiledFaceGraphLinkArray_size[sizeof(FxArray<FxCompiledFaceGraphLink>) == 0xC ? 1 : -1];

struct FxCompiledFaceGraphNode
{
    int GetCompiledNodeType(FxFaceGraphNode *node);  // 0x00A19AC0
    int nodeType;                                    // +0x00
    FxName name;                                     // +0x04
    float nodeMin;                                   // +0x08
    float oneOverNodeMin;                            // +0x0C
    float nodeMax;                                   // +0x10
    float oneOverNodeMax;                            // +0x14
    float trackValue;                                // +0x18
    float inputValue;                                // +0x1C
    float finalValue;                                // +0x20
    int operation;                                   // +0x24
    int inputOp;                                     // +0x28
    int nodeFlags;                                   // +0x2C
    FxArray<FxCompiledFaceGraphLink> links;          // +0x30
    FxArray<FxFaceGraphNodeUserProperty> properties; // +0x3C

    FxCompiledFaceGraphNode();                                     // 0x00A1B7E0
    FxCompiledFaceGraphNode(const FxCompiledFaceGraphNode &other); // 0x00A1B720
    FxCompiledFaceGraphNode(FxFaceGraphNode *node, void *owner);   // 0x00A1B290
    ~FxCompiledFaceGraphNode();                                    // 0x00A1B4A0
};

typedef char FxCompiledFaceGraphNode_size[sizeof(FxCompiledFaceGraphNode) == 0x48 ? 1 : -1];

struct FxChannelNodeState
{
    float startValue;   // +0x00
    float fromValue;    // +0x04
    float toValue;      // +0x08
    float nextValue;    // +0x0C
    float currentValue; // +0x10
    float rate;         // +0x14
    float nextRate;     // +0x18
    float startTime;    // +0x1C
    float outputValue;  // +0x20
    int mode;           // +0x24
    int nextMode;       // +0x28
    bool started;       // +0x2C
};

template <> __forceinline FxArray<FxChannelNodeState>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

typedef char FxChannelNodeState_size[sizeof(FxChannelNodeState) == 0x30 ? 1 : -1];

int FUN_00A0B7E0(unsigned int mode); // 0x00A0B7E0

// One entry in the compiled-node type table at 0x00B57BF0.
struct FxCompiledNodeType
{
    int type;
    const char *name;
    FxObject *(*create)(); // the node class's create function (none for the two engine-side node types)
};

struct FxCompiledHashEntry
{
    __forceinline FxCompiledHashEntry()
    {
    }
    __forceinline FxCompiledHashEntry(const FxString &k, const unsigned int &v)
        : key(k, FxString::CopyBuffer()), value(v)
    {
    }
    FxString key;
    unsigned int value;
};

struct FxCompiledHashBucket
{
    FxCompiledHashEntry *data;
    unsigned int capacity;
    unsigned int count;

    explicit FxCompiledHashBucket(unsigned int = 0) : data(0), capacity(0), count(0) // closure 0x00A09440
    {
    }
    ~FxCompiledHashBucket();                                             // 0x00A09450
    __declspec(noalias) void PushBack(const FxCompiledHashEntry &entry); // 0x00A15D40
};

struct FxCompiledFaceGraphHash : public FxHashTable
{
    unsigned int count;
    unsigned int removed;
    unsigned int collisions;
    unsigned int hits;
    FxCompiledHashBucket buckets[2048];

    __forceinline FxCompiledFaceGraphHash() : count(0), removed(0), collisions(0), hits(0)
    {
    }
    ~FxCompiledFaceGraphHash(); // 0x00A1B900

    FxArchive &Serialize(FxArchive &arc);                    // 0x00A1AF90
    bool Insert(const char *key, const unsigned int &value); // 0x00A16010
    bool Contains(const char *text);                         // 0x00A1A9C0
    unsigned int CountNonEmpty() const;                      // 0x00A19B20
    bool Find(const char *key, unsigned int &out);           // 0x00A1A920
};

typedef char FxCompiledFaceGraphHash_size[sizeof(FxCompiledFaceGraphHash) == 0x6010 ? 1 : -1];

class FxCompiledFaceGraph
{
  public:
    FxArray<FxCompiledFaceGraphNode> nodes; // +0x00
    FxCompiledFaceGraphHash hash;           // +0x0C

    FxCompiledFaceGraph();                                                       // 0x00A1BE10
    ~FxCompiledFaceGraph();                                                      // 0x00A1C310
    void Update(float time, FxArray<FxChannelNodeState> *states, bool *updated); // 0x00A19B60
    void VisitNode(FxFaceGraphNode *node, FxArray<FxFaceGraphNode *> *ordered,
                   FxCompiledFaceGraphHash *seen); // 0x00A1B540
    int FindNodeIndex(FxName &name);               // 0x00A1AB50
    void Compile(FxFaceGraph *graph);              // 0x00A1BE80
};

typedef char FxCompiledFaceGraph_size[sizeof(FxCompiledFaceGraph) == 0x601C ? 1 : -1];

class FxArchive;
FxArchive &__cdecl operator<<(FxArchive &arc,
                              FxCompiledFaceGraph &graph); // 0x00A1C2E0

} // namespace Face
} // namespace OC3Ent
