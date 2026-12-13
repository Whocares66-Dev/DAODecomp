#pragma once

#include "IKDNode.h"
class CCCreature;
class CCParty;

struct CreatureTreeEntry;

class KDCreatureNode : public IKDNode
{
  public:
    virtual ~KDCreatureNode()
    {
        nextByY = 0;
        nextByX = 0;
    } // slot 0, 0x0067B830
    virtual int vf04(); /* override slot 1, not yet matched */
    static void LinkSorted(IKDNode **nodes, unsigned int count, int axis);
    void SetCreature(CCCreature *creature, CCParty *party);
    void GetEntry(CreatureTreeEntry *out);
    KDCreatureNode() throw();
    CCCreature *creature;
    unsigned int flags;
    KDCreatureNode *nextByX; // +0x0C
    KDCreatureNode *nextByY; // +0x10
};
