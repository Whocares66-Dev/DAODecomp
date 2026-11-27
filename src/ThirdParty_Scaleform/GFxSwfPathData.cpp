// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShape.h"

// FUNCTION: 0x00946A30
void GFxSwfPathData::PathsIterator::ReadNextEdge()
{
    while(!IsFinished())
    {
        ReadNext();
        if (Record != Rec_NonEdge)
        break;
    }
}

// FUNCTION: 0x00946A50
GFxSwfPathData::EdgesIterator::EdgesIterator(GFxSwfPathData::PathsIterator& athIterArg) :
pPathIter(&athIterArg)
{
    EdgeIndex = 0;
    if (!(pPathIter->Record & PathsIterator::Rec_EdgeMask) && !pPathIter->IsFinished())
    pPathIter->ReadNextEdge();
}

// FUNCTION: 0x00947650
UInt GFxSwfPathData::PathsIterator::GetEdgesCount() const
{
    PathsIterator itVar(*this);
    return EdgesIterator(itVar).CalcEdgesCount();
}
