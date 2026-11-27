#pragma once
// Drafted by tools/gen_headers.py for GRendererNode: verify and fix; every line
// is from what matched files prove. sizeof 0x8 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>

class GRendererNode {
public:
  int pPrev;            // +0x0
  GRendererNode *pNext; // +0x4
};
typedef char
    GRendererNode_off_pPrev[offsetof(GRendererNode, pPrev) == 0x0 ? 1 : -1];
typedef char
    GRendererNode_off_pNext[offsetof(GRendererNode, pNext) == 0x4 ? 1 : -1];
typedef char GRendererNode_size[sizeof(GRendererNode) == 0x8 ? 1 : -1];
