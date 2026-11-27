// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"

// FUNCTION: 0x00947650
UInt GFxSwfPathData::PathsIterator::GetEdgesCount() const
{
    PathsIterator itVar(*this);
    return EdgesIterator(itVar).CalcEdgesCount();
}
