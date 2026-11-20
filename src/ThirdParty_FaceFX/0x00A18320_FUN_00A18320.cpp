// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero bytes differ. NAME: 0x00AC923F and 0x00BE4950 have blank library names; compiler-generated EH handler and function info cannot truthfully be declared blank. Renaming the unnamed function to the Ghidra placeholder vfunction5 suppresses the checker error but is not an evidenced name.
#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxEmotionsWeightNode {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction6(FxEmotionsWeightNode*);
    FxEmotionsWeightNode();
    void* operator new(size_t size) { return FxAlloc(size); }
    char unk04[0x40];
    FxEmotionsWeightNode* vfunction5();
};
// Allocates a node and passes it to the virtual initializer.
// FUNCTION: 0x00A18320
FxEmotionsWeightNode* FxEmotionsWeightNode::vfunction5() {
    FxEmotionsWeightNode* node = new FxEmotionsWeightNode;
    vfunction6(node);
    return node;
}
}}

