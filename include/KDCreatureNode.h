#pragma once

#include "IKDNode.h"
class CCCreature;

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
    void SetCreature(CCCreature *creature, int unused);
    void GetEntry(CreatureTreeEntry *out);
    KDCreatureNode() throw();
    CCCreature *creature;
    unsigned int flags;
    union {
        KDCreatureNode *nextByX;
        KDCreatureNode *next;
    }; // +0xC
    union {
        KDCreatureNode *nextByY;
        KDCreatureNode *next2;
    }; // +0x10
};
