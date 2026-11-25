// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"

// Creates the highlight description on first use; returns its highlighter.
// FUNCTION: 0x009940B0
GFxTextHighlighter* GFxTextDocView::CreateHighlighterManager()
{
    if (!pHighlight)
        pHighlight = new HighlightDesc;
    return &pHighlight->HighlightManager;
}