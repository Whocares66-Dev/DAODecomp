// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLog.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxDlist.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxFilterDesc.h"

// FUNCTION: 0x009DB470
void GFxDisplayList::AddDisplayObject(const GFxCharPosInfo &pos, GFxCharacter* ch, bool replaceIfDepthIsOccupied)
{
    int depth = pos.Depth;
    int index = FindDisplayIndex(depth);

    if (replaceIfDepthIsOccupied)
    {
        if (index >= 0 && index < (int)DisplayObjectArray.size())
        {
            if (DisplayObjectArray[index].GetDepth() == depth)
            {
                RemoveEntryAtIndex(index);
            }
        }
    }

    ch->SetDepth(depth);

    DisplayEntry di;
    di.SetCharacter(ch);

    di.pCharacter->SetDepth(depth);
    di.pCharacter->SetCxform(pos.ColorTransform);
    di.pCharacter->SetMatrix(pos.Matrix_1);
    di.pCharacter->SetRatio(pos.Ratio);
    di.pCharacter->SetClipDepth(pos.ClipDepth);
    di.pCharacter->SetBlendMode(pos.BlendMode);
    if (pos.TextFilter)
        di.pCharacter->SetFilters(*pos.TextFilter);

    DisplayObjectArray.insert(index, di);
    ch->OnEventLoad();
}
