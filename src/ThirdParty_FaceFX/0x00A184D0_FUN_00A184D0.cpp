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
class FxCurrentTimeNode : public FxFaceGraphNode {
public:
    static void* operator new(size_t n) { return FxAlloc(n); }
    virtual ~FxCurrentTimeNode();
    virtual FxFaceGraphNode* Clone();
};
// Allocates a delta node and copies the source into it through a virtual call.
// FUNCTION: 0x00A184D0
FxFaceGraphNode* FxCurrentTimeNode::Clone() {
    FxCurrentTimeNode* node = new FxCurrentTimeNode;
    vf5(node);
    return node;
}
} }


