#include "OC3Ent/Face/FxAnimGroupNode.h"
#include "OC3Ent/Face/FxAnimGroup.h"

inline void *operator new(unsigned, void *p)
{
    return p;
}

inline void operator delete(void *, void *)
{
}

// From
// src/ThirdParty_FaceFX/0x0084E900_OC3Ent_Face_FxAnimGroupNode_Construct.cpp

// FUNCTION: 0x0084E900
void __cdecl OC3Ent::Face::FxAnimGroupNode::Construct(void *node)
{
    new (node) FxAnimGroupNode();
}

// FUNCTION: 0x00A0A1A0
void OC3Ent::Face::FxAnimGroupNode::CopyConstruct(FxAnimGroupNode *dest, const FxAnimGroupNode &source)
{
    new (&dest->group) FxAnimGroup(source.group);
    if (dest)
    {
        dest->next = source.next;
        dest->prev = source.prev;
    }
}
