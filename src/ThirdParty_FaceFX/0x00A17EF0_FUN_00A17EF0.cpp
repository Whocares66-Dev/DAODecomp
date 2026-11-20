#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*);
class FxMorphTargetNode {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(FxMorphTargetNode*);
    FxMorphTargetNode();
    static void* operator new(size_t n) { return FxAlloc(n); }
    static void operator delete(void* p) { FxFree(p); }
    int pad[16];
    FxMorphTargetNode* vfunction5();
};
// Allocates a morph target node and passes it to the virtual initializer.
// FUNCTION: 0x00A17EF0
FxMorphTargetNode* FxMorphTargetNode::vfunction5() {
    FxMorphTargetNode* node = new FxMorphTargetNode;
    v5(node);
    return node;
}
} }
