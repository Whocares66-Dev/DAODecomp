// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxVirtualPathIterator.h"

// FUNCTION: 0x009476B0
template <>
GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>::GFxVirtualPathIterator(const GFxShapeBase *pdef) : PathIter(pdef)
{
    if (PathIter.IsFinished())
    {
        State.State = (StateInfo::StateType)4;
        return;
    }
    State.State = StateInfo::St_Setup;
    PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
    EdgeIter = PathIter.GetEdgesIterator();
    EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
}

// FUNCTION: 0x00947750
template <> bool GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>::GetNext(StateInfo *pinfo)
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
            GFxPathData::EdgesIterator::Edge edge;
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
            State.State = (StateInfo::StateType)4;
            break;
        }
        if (PathIter.IsNewShape())
            PathIter.Skip();
        State.State = StateInfo::St_Setup;
        PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
        EdgeIter = GFxPathData::EdgesIterator(PathIter);
        EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
        break;
    }
    return pinfo->State != 4;
}

// FUNCTION: 0x00948D40
template <>
GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GFxVirtualPathIterator(const GFxShapeBase *pdef)
    : PathIter(pdef)
{
    if (PathIter.IsFinished())
    {
        State.State = (StateInfo::StateType)4;
        return;
    }
    State.State = StateInfo::St_Setup;
    PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
    EdgeIter = PathIter.GetEdgesIterator();
    EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
}

// FUNCTION: 0x00948DF0
template <> bool GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GetNext(StateInfo *pinfo)
{
    *pinfo = State;
    switch (State.State)
    {
    case StateInfo::St_Setup:
    case StateInfo::St_Edge:
        if (EdgeIter.IsFinished())
            State.State = StateInfo::St_NewShape;
        else
        {
            GFxSwfPathData::EdgesIterator::Edge edge;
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
            State.State = (StateInfo::StateType)4;
            break;
        }
        if (PathIter.IsNewShape())
            PathIter.Skip();
        State.State = StateInfo::St_Setup;
        PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
        EdgeIter = GFxSwfPathData::EdgesIterator(PathIter);
        EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
        break;
    }
    return pinfo->State != 4;
}
