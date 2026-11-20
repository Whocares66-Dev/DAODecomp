// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00AC8128 and 0x00BE3A2C have blank library names, but compiler-generated EH handler and funcinfo have nonempty names. Score 8, zero bytes differ. Linkage, qualifiers, parameter types and renaming tested; arbitrary rename hides the checker errors but is unsupported by naming evidence. Suspect checker mishandles unnamed compiler-generated EH references.
#include <intrin.h>
namespace OC3Ent { namespace Face {
struct FxAnimGroup {
    int unk0, unk4, unk8, unkC, unk10;
    FxAnimGroup(const FxAnimGroup&);
    ~FxAnimGroup();
};
struct FxAnimGroupNode {
    FxAnimGroup group;
    FxAnimGroupNode* unk14;
    FxAnimGroupNode* unk18;
    FxAnimGroupNode(const FxAnimGroup& g, FxAnimGroupNode* p, FxAnimGroupNode* q) : group(g), unk14(p), unk18(q) {}
};
void* __cdecl FxAlloc(unsigned int);
}}
void __cdecl FxFace_CopyAnimGroup(OC3Ent::Face::FxAnimGroup*, OC3Ent::Face::FxAnimGroup*);
// Inserts a copied animation group into a linked list.
// FUNCTION: 0x00A0A4F0
OC3Ent::Face::FxAnimGroupNode** __fastcall FxFace_InsertAnimationGroup(int* list, void*, OC3Ent::Face::FxAnimGroupNode** out, const OC3Ent::Face::FxAnimGroup& group, OC3Ent::Face::FxAnimGroupNode* pos)
{
    using namespace OC3Ent::Face;
    FxAnimGroupNode* node = (FxAnimGroupNode*)FxAlloc(0x1c);
    FxAnimGroupNode* prev = pos->unk18;
    {
        FxAnimGroupNode temp(group, pos, prev);
        FxFace_CopyAnimGroup(&node->group, &temp.group);
    }
    node->unk18->unk14 = node;
    node->unk14->unk18 = node;
    _ReadWriteBarrier();
    ++list[1];
    *out = node;
    return out;
}



