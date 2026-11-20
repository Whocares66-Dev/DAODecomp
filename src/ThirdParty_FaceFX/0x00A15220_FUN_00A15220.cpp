#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxFaceGraphNode {
public:
    FxFaceGraphNode();
    virtual void vf0();
    virtual void vf1();
    virtual ~FxFaceGraphNode();
    virtual void vf3();
    virtual FxFaceGraphNode* Clone();
    virtual void vf5(FxFaceGraphNode*);
    char pad[0x40];
};
class FxCombinerNode : public FxFaceGraphNode {
public:
    static void* operator new(size_t n) { return FxAlloc(n); }
    virtual ~FxCombinerNode();
    virtual FxFaceGraphNode* Clone();
};
// Allocates a delta node and copies the source into it through a virtual call.
// FUNCTION: 0x00A15220
FxFaceGraphNode* FxCombinerNode::Clone() {
    FxCombinerNode* node = new FxCombinerNode;
    vf5(node);
    return node;
}
} }


