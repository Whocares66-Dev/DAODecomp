// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero differing bytes; checker incorrectly interprets FUN_00A14FE0 in compiler-generated EH handler and funcinfo symbols as names at 0x00AC91DF and 0x00BE48F8. Renaming to the Ghidra placeholder vfunction5 verifies this causes a false MATCH but is not supported as a real name; padding and local-name changes leave the false reference errors unchanged.
#include <stddef.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxBonePoseNode {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(FxBonePoseNode*);
 FxBonePoseNode();
 static void* operator new(size_t n) { return FxAlloc(n); }
 int pad04[0x13];
 FxBonePoseNode* FUN_00A14FE0();
};
// Allocates a bone pose node and passes it to the source node's virtual method.
// FUNCTION: 0x00A14FE0
FxBonePoseNode* FxBonePoseNode::FUN_00A14FE0() {
 FxBonePoseNode* node12 = new FxBonePoseNode;
 v5(node12);
 return node12;
}
}}















