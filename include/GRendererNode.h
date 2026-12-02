#pragma once
// Drafted by tools/gen_headers.py for GRendererNode: verify and fix; every line
// is from what matched files prove. sizeof 0x8 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>

class GRendererNode
{
  public:
    int pPrev;            // +0x0
    GRendererNode *pNext; // +0x4

    GRendererNode()
    {
    }
    // Inserts this node at the head of proot's list (GTextureImplNode ctor 0x00A276F0).
    GRendererNode(GRendererNode *proot)
    {
        pNext = proot->pNext;
        pPrev = reinterpret_cast<int>(proot);
        proot->pNext->pPrev = reinterpret_cast<int>(this);
        proot->pNext = this;
    }
};
typedef char GRendererNode_off_pPrev[offsetof(GRendererNode, pPrev) == 0x0 ? 1 : -1];
typedef char GRendererNode_off_pNext[offsetof(GRendererNode, pNext) == 0x4 ? 1 : -1];
typedef char GRendererNode_size[sizeof(GRendererNode) == 0x8 ? 1 : -1];
