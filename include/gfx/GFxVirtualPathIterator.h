#ifndef INC_GFXVIRTUALPATHITERATOR_H
#define INC_GFXVIRTUALPATHITERATOR_H

#include "GFxShapeBase.h"
#include "GFxShape.h"

// A shape's path data walked as a stream of StateInfo records (setup, edges, end of
// shape); GetPathsIterator of GFxShapeNoStyles (0x00948CA0, 0x74 bytes) and
// GFxConstShapeNoStyles (0x0094A1E0, 0xA4 bytes) return one. State 4 ends the walk.
template <class ShapeDef, class PathData> class GFxVirtualPathIterator : public GFxShapeBase::PathsIterator
{
    typename PathData::PathsIterator PathIter;
    typename PathData::EdgesIterator EdgeIter;
    StateInfo State;

  public:
    GFxVirtualPathIterator(const GFxShapeBase *pdef);
    virtual bool GetNext(StateInfo *pinfo);
};

#endif
