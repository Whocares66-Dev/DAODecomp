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
class FxCompiledFaceGraph;

struct FxCompiledFaceGraphLink
{
    FxCompiledFaceGraphLink(unsigned index, int type, const FxArray<float> &values)
        : nodeIndex(index), linkFnType(type), params(values)
    {
    }
    FxCompiledFaceGraphLink() : nodeIndex(~0u), linkFnType(-1), params(0)
    {
    }

    unsigned int nodeIndex; // +0x00
    int linkFnType;         // +0x04
    FxArray<float> params;  // +0x08
};

void FUN_00A1AB80(FxCompiledFaceGraphLink *first, FxCompiledFaceGraphLink *end);

// Array storage owns the constructed links during copy construction and growth.
template <> struct FxArrayStorage<FxCompiledFaceGraphLink> : public FxArrayFields<FxCompiledFaceGraphLink>
{
    FxArrayStorage()
    {
    }

    explicit FxArrayStorage(unsigned length)
    {
        data = AllocateArrayStorage<FxCompiledFaceGraphLink>(length);
        capacity = length;
        count = 0;
    }

    inline ~FxArrayStorage();
};

template <> inline FxArray<FxCompiledFaceGraphLink>::~FxArray();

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

    FxCompiledFaceGraphNode();                                                  // 0x00A1B7E0
    FxCompiledFaceGraphNode(const FxCompiledFaceGraphNode &other);              // 0x00A1B720
    FxCompiledFaceGraphNode(FxFaceGraphNode *node, FxCompiledFaceGraph *owner); // 0x00A1B290
    ~FxCompiledFaceGraphNode();                                                 // 0x00A1B4A0
};

template <> inline FxArrayStorage<FxCompiledFaceGraphNode>::FxArrayStorage(unsigned length)
{
    Initialize(length);
}

template <> FxArrayStorage<FxCompiledFaceGraphNode>::~FxArrayStorage();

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

template <> inline FxArray<FxChannelNodeState>::~FxArray()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

int FUN_00A0B7E0(unsigned int mode); // 0x00A0B7E0

// One entry in the compiled-node type table at 0x00B57BF0.
struct FxCompiledNodeType
{
    int type;
    const char *name;
    FxObject *(*create)(); // the node class's create function (none for the two engine-side node types)
};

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

FxArchive &__cdecl operator<<(FxArchive &arc,
                              FxCompiledFaceGraph &graph); // 0x00A1C2E0

} // namespace Face
} // namespace OC3Ent
