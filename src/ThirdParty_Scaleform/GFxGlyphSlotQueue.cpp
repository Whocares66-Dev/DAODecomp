// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxGlyphCache.h"

// FUNCTION: 0x00972E00 GFxGlyphSlotQueue::SendGlyphToBack
#pragma inline_depth(0)
void SendGlyphToBack(GFxGlyphSlotQueue &queue, GFxGlyphNode *node)
{
    queue.SendGlyphToBack(node);
}
#pragma inline_depth()
