// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"

// Deletes every sticky variable node and empties the hash (called from
// ~GFxMovieRoot 0x0095B470).
// FUNCTION: 0x00955A40
void GFxMovieRoot::ClearStickyVariables()
{
    GASStringHash<StickyVarNode *>::iterator ihashVar = StickyVariables.begin();
    for (; ihashVar != StickyVariables.end(); ++ihashVar)
    {
        StickyVarNode *nodeVar = ihashVar->second;
        while (nodeVar)
        {
            StickyVarNode *pVar = nodeVar;
            nodeVar = pVar->pNext;
            delete pVar;
        }
    }
    StickyVariables.clear();
}
