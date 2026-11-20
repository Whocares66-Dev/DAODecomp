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
    char pad[0x30];
};
class FxGenericTargetNode : public FxFaceGraphNode {
public:
    FxGenericTargetNode() : flag(false) {}
    static void* operator new(size_t n) { return FxAlloc(n); }
    virtual ~FxGenericTargetNode();
    virtual FxFaceGraphNode* Clone();
    bool flag;
    char unk35[0xF];
};
// Allocates a generic target node and copies this into it through a virtual call.
// FUNCTION: 0x00A155A0
FxFaceGraphNode* FxGenericTargetNode::Clone() {
    FxGenericTargetNode* node = new FxGenericTargetNode;
    vf5(node);
    return node;
}
} }
