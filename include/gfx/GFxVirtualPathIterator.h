#ifndef INC_GFXVIRTUALPATHITERATOR_H
#define INC_GFXVIRTUALPATHITERATOR_H

#include "GFxShapeBase.h"
#include "GFxShape.h"

// A shape's path data walked as a stream of StateInfo records (setup, edges, end of
// shape); GetPathsIterator of GFxShapeNoStyles (0x00948CA0, 0x74 bytes) and
// GFxConstShapeNoStyles (0x0094A1E0, 0xA4 bytes) return one. St_End ends the walk.
template <class ShapeDef, class PathData> class GFxVirtualPathIterator : public GFxShapeBase::PathsIterator
{
    typename PathData::PathsIterator PathIter;
    typename PathData::EdgesIterator EdgeIter;
    StateInfo State;

  public:
    GFxVirtualPathIterator(const GFxShapeBase *pdef);
    virtual bool GetNext(StateInfo *pinfo);
};

template <class ShapeDef, class PathData>
GFxVirtualPathIterator<ShapeDef, PathData>::GFxVirtualPathIterator(const GFxShapeBase *pdef) : PathIter(pdef)
{
    if (PathIter.IsFinished())
    {
        State.State = StateInfo::St_End;
        return;
    }
    State.State = StateInfo::St_Setup;
    PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
    EdgeIter = PathIter.GetEdgesIterator();
    EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
}

template <class ShapeDef, class PathData> bool GFxVirtualPathIterator<ShapeDef, PathData>::GetNext(StateInfo *pinfo)
{
    *pinfo = State;
    switch (State.State)
    {
    case StateInfo::St_Setup:
    case StateInfo::St_Edge:
        if (EdgeIter.IsFinished())
        {
            State.State = StateInfo::St_NewShape;
            PathIter.AdvanceBy(EdgeIter);
        }
        else
        {
            typename PathData::EdgesIterator::Edge edge;
            EdgeIter.GetEdge(&edge);
            State.Edge.Cx = edge.Cx;
            State.State = StateInfo::St_Edge;
            State.Edge.Cy = edge.Cy;
            State.Edge.Curve = edge.Curve;
            State.Edge.Ax = edge.Ax;
            State.Edge.Ay = edge.Ay;
        }
        break;
    case StateInfo::St_NewShape:
        if (PathIter.IsFinished())
        {
            State.State = StateInfo::St_End;
            break;
        }
        if (PathIter.IsNewShape())
            PathIter.Skip();
        State.State = StateInfo::St_Setup;
        PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
        EdgeIter = typename PathData::EdgesIterator(PathIter);
        EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
        break;
    }
    return pinfo->State != StateInfo::St_End;
}

#endif
