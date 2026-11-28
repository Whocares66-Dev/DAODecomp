#pragma once
// KDCreatureTree: the static functions over a CCArea's creature k-d tree
// (CCArea::creatureTree, +0x584). The tree's nodes are KDCreatureBranch and
// KDCreatureNode (both IKDNode).
class IKDNode;

class KDCreatureTree
{
  public:
    static void __stdcall RemoveCreature(IKDNode *root,
                                         void *creature); // 0x0067B4F0, ret 8
};
