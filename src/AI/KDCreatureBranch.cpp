#include "KDCreatureBranch.h"
#include "KDCreatureNode.h" // verified class header (tools/adopt.py)

typedef int(__thiscall *NodeKindQuery)(void *);

class KDEntrySub
{
  public:
    char pad0[0x278];
    NodeMask8 mask;
};

class KDEntry
{
  public:
    char pad0[0x41c];
    KDEntrySub *sub;
};

// From src/AI/0x0067A2D0_KDCreatureBranch_GetSplit.cpp
// FUNCTION: 0x0067A2D0
void KDCreatureBranch::GetSplit(int *outAxis, float *outSplit) const
{
    *outAxis = axis;
    *outSplit = split;
}

// From src/AI/0x0067E3B0_KDCreatureBranch_KDCreatureBranch.cpp
// FUNCTION: 0x0067E3B0
KDCreatureBranch::KDCreatureBranch() throw()
{
    split = 0.0f;
    left = 0;
    right = 0;
    axis = 0;
    roomMask[4] = 0;
    roomMask[5] = 0;
    roomMask[6] = 0;
    roomMask[7] = 0;
    roomMask[0] = 0;
    roomMask[1] = 0;
    roomMask[2] = 0;
    roomMask[3] = 0;
}

// From src/AI/0x0067E420_KDCreatureBranch_GetNodeMasks.cpp
// FUNCTION: 0x0067E420
NodeMask8 *KDCreatureBranch::GetNodeMasks(NodeMask8 *out, void *node)
{
    // The binary reads the result of slot 1, which the headers declare void.
    if ((*(NodeKindQuery **)node)[1](node) == 1)
    {
        *out = *(NodeMask8 *)((KDCreatureBranch *)node)->roomMask;
        return out;
    }
    unsigned int entryBuf[2];
    ((KDCreatureNode *)node)->GetEntry(entryBuf);
    KDEntry *entry = (KDEntry *)entryBuf[0];
    NodeMask8 tmp;
    memset(&tmp, 0, 32);
    memset(&tmp, 0, 16);
    if (entry->sub != 0)
    {
        tmp = entry->sub->mask;
    }
    *out = tmp;
    return out;
}

// From src/AI/0x0067F960_KDCreatureBranch_Set.cpp
// FUNCTION: 0x0067F960
void KDCreatureBranch::Set(void *param_1, void *param_2, int param_3, float param_4)
{
    unsigned int a[8];
    unsigned int b[8];
    split = param_4;
    left = param_1;
    axis = param_3;
    right = param_2;
    GetNodeMasks(reinterpret_cast<NodeMask8 *>(a), param_1);
    GetNodeMasks(reinterpret_cast<NodeMask8 *>(b), param_2);
    unsigned int *p;
    p = roomMask + 4;
    *p = *p | a[4];
    p = roomMask + 5;
    *p = *p | a[5];
    p = roomMask + 6;
    *p = *p | a[6];
    p = roomMask + 7;
    *p = *p | a[7];
    roomMask[4] |= b[4];
    roomMask[5] |= b[5];
    roomMask[6] |= b[6];
    roomMask[7] |= b[7];
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int IKDNode::vf04()
{
    return 2;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int KDCreatureBranch::vf04()
{
    return 1;
}
