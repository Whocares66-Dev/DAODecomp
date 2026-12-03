#include "CCCreature.h"
#include "KDCreatureNode.h"

// From src/AI/0x0067A270_KDCreatureNode_LinkSorted.cpp
// FUNCTION: 0x0067A270
void KDCreatureNode::LinkSorted(void *nodes, unsigned int count, int axis)
{
    unsigned int n = count - 1;
    unsigned int i = 0;
    if (axis == 0)
    {
        if (n > 0)
        {
            do
            {
                KDCreatureNode *a = ((KDCreatureNode **)nodes)[i];
                KDCreatureNode *b = ((KDCreatureNode **)nodes)[i + 1];
                a->nextByY = b;
                i = i + 1;
            } while (i < n);
        }
    }
    else if (n > 0)
    {
        do
        {
            KDCreatureNode *a = ((KDCreatureNode **)nodes)[i];
            KDCreatureNode *b = ((KDCreatureNode **)nodes)[i + 1];
            a->nextByX = b;
            i = i + 1;
        } while (i < n);
    }
}

// From src/AI/0x0067A2F0_KDCreatureNode_SetCreature.cpp
// FUNCTION: 0x0067A2F0
void KDCreatureNode::SetCreature(void *creature, int unused)
{
    flags = 0;
    nextByX = 0;
    nextByY = 0;
    this->creature = creature;
    CCCreature *c = (CCCreature *)creature;
    if (c->IsDead() == 1)
        flags |= 1;
    if ((unsigned char)c->IsActive())
        flags |= 4;
    if (c->InPartyByte())
        flags |= 2;
}

// From src/AI/0x0067A350_KDCreatureNode_GetEntry.cpp
// FUNCTION: 0x0067A350
void KDCreatureNode::GetEntry(unsigned int *out)
{
    *out = unk4;
    out[1] = unk8;
}

// From src/AI/0x0067B810_KDCreatureNode_KDCreatureNode.cpp
// FUNCTION: 0x0067B810
KDCreatureNode::KDCreatureNode() throw()
{
    flags = 0;
    creature = 0;
    nextByX = 0;
    nextByY = 0;
}

KDCreatureNode::~KDCreatureNode()
{
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int KDCreatureNode::vf04()
{
    return 0;
}
// FUNCTION: 0x0067D390 std::vector<unsigned int>::size
template std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
