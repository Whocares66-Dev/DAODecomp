#include "KDCreatureBranch.h"  // verified class header (tools/adopt.py)
// Both verified headers declare IKDNode; retain the branch header's base name.
#define IKDNode KDCreatureNodeHeaderBase
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)
#undef IKDNode

// Slot 1 returns the node kind in the binary; the headers still declare void.
typedef int (__thiscall *NodeKindQuery)(void*);

struct KDCreature {
    int pad0[0x48];
    float f120;
    float f124;
};

class KDCreatureTree {
public:
    static void __stdcall RemoveCreature(KDCreatureNode* node, void* creature);
};

// FUNCTION: 0x0067B4F0
void __stdcall KDCreatureTree::RemoveCreature(KDCreatureNode* node, void* creature)
{
    unsigned int entry[2];
    int branch = (*(NodeKindQuery**)node)[1](node);
    KDCreature* c = (KDCreature*)creature;
    if (branch) {
        do {
            float split;
            ((KDCreatureBranch*)node)->GetSplit((int*)&creature, &split);
            if (split >= (creature == 0 ? (double)c->f120 : (double)c->f124))
                node = (KDCreatureNode*)((KDCreatureBranch*)node)->left;
            else
                node = (KDCreatureNode*)((KDCreatureBranch*)node)->right;
        } while ((*(NodeKindQuery**)node)[1](node));
    }
    node->GetEntry(entry);
    if (entry[0] == (unsigned int)c)
        node->creature = 0;
}
