#pragma once
// sizeof 0x8; 0 virtual slots of its own, 0 overrides.
#include <stddef.h>

class GRendererNode
{
  public:
    GRendererNode * pPrev;            // +0x0
    GRendererNode *pNext; // +0x4

    GRendererNode()
    {
    }
    // Inserts this node at the head of proot's list (GTextureImplNode ctor 0x00A276F0).
    GRendererNode(GRendererNode *proot)
    {
        pNext = proot->pNext;
        pPrev = proot;
        proot->pNext->pPrev = this;
        proot->pNext = this;
    }

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = 0;
        pNext = 0;
    }
};
