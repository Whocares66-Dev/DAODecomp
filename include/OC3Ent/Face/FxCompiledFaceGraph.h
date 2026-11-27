#pragma once
// OC3Ent::Face::FxCompiledFaceGraph: 0x601C bytes (embedded in FxActor at +0x3C).
// Proven by 0x00A1BE80 (Compile), 0x00A19B60 (Update), and 0x00A1C310 (~FxCompiledFaceGraph).
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent {
namespace Face {

class FxArchive;
class FxFaceGraph;
class FxFaceGraphNode;

struct FxCompiledFaceGraphLink {
    unsigned int nodeIndex;     // +0x00
    int linkFnType;             // +0x04
    float* linkFnParams;        // +0x08
    unsigned int paramsCapacity;// +0x0C
    unsigned int paramsCount;   // +0x10
};

typedef char FxCompiledFaceGraphLink_size[sizeof(FxCompiledFaceGraphLink) == 0x14 ? 1 : -1];

struct FxCompiledFaceGraphNode {
    int nodeType;               // +0x00
    int unk04;                  // +0x04
    float nodeMin;              // +0x08
    float oneOverNodeMin;       // +0x0C
    float nodeMax;              // +0x10
    float oneOverNodeMax;       // +0x14
    float trackValue;           // +0x18
    float inputValue;           // +0x1C
    float finalValue;           // +0x20
    int operation;              // +0x24
    int inputOp;                // +0x28
    int unk2C;                  // +0x2C
    FxCompiledFaceGraphLink* links; // +0x30
    unsigned int linksCapacity; // +0x34
    unsigned int linksCount;    // +0x38
    char pad3C[12];             // +0x3C

    FxCompiledFaceGraphNode(FxFaceGraphNode* node, void* owner);  // 0x00A1B290
    ~FxCompiledFaceGraphNode();                                   // 0x00A1B4A0
};

typedef char FxCompiledFaceGraphNode_size[sizeof(FxCompiledFaceGraphNode) == 0x48 ? 1 : -1];

struct FxChannelNodeState {
    float startValue;           // +0x00
    float fromValue;            // +0x04
    float toValue;              // +0x08
    float nextValue;            // +0x0C
    float currentValue;         // +0x10
    float rate;                 // +0x14
    float nextRate;             // +0x18
    float startTime;            // +0x1C
    float outputValue;          // +0x20
    int mode;                   // +0x24
    int nextMode;               // +0x28
    bool started;               // +0x2C
    char pad2D[3];              // +0x2D
};

typedef char FxChannelNodeState_size[sizeof(FxChannelNodeState) == 0x30 ? 1 : -1];

struct FxChannelBank {
    FxChannelNodeState* entries;// +0x00
    unsigned int capacity;      // +0x04
    unsigned int count;         // +0x08
};

struct FxCompiledHashEntry {
    FxString key;
    unsigned int value;
};

struct FxCompiledHashBucket {
    FxCompiledHashEntry* data;
    unsigned int capacity;
    unsigned int count;

    FxCompiledHashBucket();     // 0x00A09440
    ~FxCompiledHashBucket();    // 0x00A09450
};

struct FxCompiledFaceGraphHash {
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    unsigned int unkC;
    FxCompiledHashBucket buckets[2048];

    __forceinline FxCompiledFaceGraphHash() : unk0(0), unk4(0), unk8(0), unkC(0) {}
    ~FxCompiledFaceGraphHash();  // 0x00A1B900

    FxArchive& Serialize(FxArchive& arc);  // 0x00A1AF90
    void FUN_00A1B690();                                           // 0x00A1B690
    bool FUN_00A16010(const char* key, const unsigned int& value); // 0x00A16010
    bool FUN_00A1A9C0(const char* text);  // 0x00A1A9C0
    unsigned int CountNonEmpty() const;  // 0x00A19B20
    bool FUN_00A1A920(const char* key, unsigned int& out);         // 0x00A1A920
};

typedef char FxCompiledFaceGraphHash_size[sizeof(FxCompiledFaceGraphHash) == 0x6010 ? 1 : -1];

class FxCompiledFaceGraph {
public:
    FxArray<FxCompiledFaceGraphNode> nodes;  // +0x00
    FxCompiledFaceGraphHash hash;    // +0x0C

    FxCompiledFaceGraph();  // 0x00A1BE10
    ~FxCompiledFaceGraph();                                        // 0x00A1C310
    void Update(float time, FxChannelBank* states, bool* updated); // 0x00A19B60
    void FUN_00A1B540(FxFaceGraphNode* node, void* ordered, FxCompiledFaceGraphHash* seen); // 0x00A1B540
    void FUN_00A1BE80(FxFaceGraph* graph);                         // 0x00A1BE80
};

typedef char FxCompiledFaceGraph_size[sizeof(FxCompiledFaceGraph) == 0x601C ? 1 : -1];

class FxArchive;
FxArchive& __cdecl operator<<(FxArchive& arc, FxCompiledFaceGraph& graph);  // 0x00A1C2E0

}
}
