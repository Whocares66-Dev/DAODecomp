// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GMemory.h"
#include <stddef.h>
#include <string.h>

#ifndef INC_GTESSELLATOR_H
#define INC_GTESSELLATOR_H

#include "gfx/GTessellator.h"

#ifdef GDEBUGDRAW
#include "AggDraw.h"
extern AggDraw *DrawPtr;
#endif

inline bool GTessellator::forwardMax(int idxArg, int endArg) const
{
    if (idxArg >= endArg)
        return true;
    return Vertices[idxArg + 1].y <= Vertices[idxArg].y;
}

inline bool GTessellator::reverseMax(int idxArg, int startArg) const
{
    if (idxArg <= startArg)
        return true;
    return Vertices[idxArg - 1].y <= Vertices[idxArg].y;
}

// Inlined into perceiveStyles (0x009E3DF0): +dir/-dir under the non-zero
// rule, a parity flip of both styles under even-odd.
inline void GTessellator::addStyles(const MonoChainType *mcArg)
{
    unsigned lsVar = mcArg->leftStyle;
    unsigned rsVar = mcArg->rightStyle;
    if (FillRule == FillNonZero)
    {
        StyleCounts[lsVar] += mcArg->dir;
        StyleCounts[rsVar] -= mcArg->dir;
    }
    else
    {
        StyleCounts[lsVar] ^= 1;
        StyleCounts[rsVar] ^= 1;
    }
}

struct GFxByteBufferCopy
{
    unsigned int count;
    unsigned int size;
    void *data;
    GFxByteBufferCopy &operator=(const GFxByteBufferCopy &other);
};

// FUNCTION: 0x009D7930 GPodBVector<GTessellator::PendingEndType,6>::allocateBlock
// FUNCTION: 0x009D79A0 GPodBVector<unsigned int,10>::allocateBlock
// FUNCTION: 0x009E1890 GPodBVector<GTessellator::EdgeType,10>::allocateBlock
// FUNCTION: 0x009E37A0 GTessellator::pendingMonotoneStyle
// FUNCTION: 0x009E37C0 GTessellator::startingMonotoneStyle
// FUNCTION: 0x009E38B0 GAlg::UpperBound<GPodVector<GTessellator::MonoChainType *>,GTessellator::MonoChainType *,bool (__cdecl*)(GTessellator::MonoChainType const *,GTessellator::MonoChainType const *)>
// FUNCTION: 0x009E3BF0 GAlg::SwapElements<GTessellator::MonotoneType>
// FUNCTION: 0x009E4980 GPodVector<GTessellator::MonoChainType *>::operator=
// FUNCTION: 0x009E49F0 GPodVector<GTessellator::ScanChainType>::operator=
// FUNCTION: 0x009E4A80 GPodBVector<GTessellator::MonoChainType,6>::allocateBlock
// FUNCTION: 0x009E4AF0 GPodBVector<GTessellator::BaseLineType,4>::allocateBlock
// FUNCTION: 0x009E4C40 GPodBVector<unsigned int,8>::allocateBlock
// FUNCTION: 0x009E4D20 GAlg::InsertionSort<GPodBVector<GTessellator::IntersectionType,6>,bool (__cdecl*)(GTessellator::IntersectionType const &,GTessellator::IntersectionType const &)>
// FUNCTION: 0x009E4ED0 GAlg::QuickSort<GPodBVector<unsigned int,10>,GTessellator::CmpScanbeams>
// FUNCTION: 0x009E53E0 GAlg::QuickSort<GPodBVector<GTessellator::MonotoneType,6>,bool (__cdecl*)(GTessellator::MonotoneType const &,GTessellator::MonotoneType const &)>
// FUNCTION: 0x009E5E50 GPodBVector<GPointType,10>::add
// FUNCTION: 0x009E5E90 GPodBVector<GTessellator::BaseLineType,4>::add
// FUNCTION: 0x009E5ED0 GPodBVector<GTessellator::PendingEndType,6>::add
// FUNCTION: 0x009E5F10 GPodBVector<GTessellator::MonotoneType,6>::add
// FUNCTION: 0x009E5F70 GPodBVector<unsigned int,8>::add
// FUNCTION: 0x009E5FB0 GPodBVector<GTessellator::TriangleType,10>::add

// FUNCTION: 0x009DD370 GPodVector<unsigned int>::allocate

// FUNCTION: 0x009E37D0
inline bool GTessellator::monoChainLess(const MonoChainType *aArg, const MonoChainType *bArg)
{
    return aArg->ySort < bArg->ySort;
}

// FUNCTION: 0x009E37F0
inline bool GTessellator::styleLess(const MonotoneType &aArg, const MonotoneType &bArg)
{
    return aArg.style < bArg.style;
}

// FUNCTION: 0x009E3810
inline bool GTessellator::activeChainLess(const MonoChainType *aArg, const MonoChainType *bArg)
{
    if (aArg->xb != bArg->xb)
        return aArg->xb < bArg->xb;
    return aArg->xt < bArg->xt;
}

// FUNCTION: 0x009E3850
inline bool GTessellator::intersectionLess(const IntersectionType &aArg, const IntersectionType &bArg)
{
    return aArg.y < bArg.y;
}

// FUNCTION: 0x009E3870
inline GTessellator::CoordType GTessellator::distanceSquare(const VertexType &v1Arg, const VertexType &v2Arg)
{
    GCoordType dxVar = v2Arg.x - v1Arg.x;
    GCoordType dyVar = v2Arg.y - v1Arg.y;
    return dxVar * dxVar + dyVar * dyVar;
}

// FUNCTION: 0x009E3900 GTessBaseLineIterator<GPodVector<GTessellator::ScanChainType>>::Next

// FUNCTION: 0x009E3970 GAlg::QuickSort<GPodVector<GTessellator::MonoChainType *>>

// FUNCTION: 0x009E3C60
inline bool GTessellator::forwardMin(int idxArg, int startArg) const
{
    CoordType yVar = Vertices[idxArg].y;
    if (idxArg <= startArg)
        return Vertices[idxArg + 1].y > yVar;
    return Vertices[idxArg - 1].y >= yVar && Vertices[idxArg + 1].y > yVar;
}

// FUNCTION: 0x009E3D10
inline bool GTessellator::reverseMin(int idxArg, int endArg) const
{
    CoordType yVar = Vertices[idxArg].y;
    if (idxArg >= endArg)
        return Vertices[idxArg - 1].y > yVar;
    return Vertices[idxArg - 1].y > yVar && Vertices[idxArg + 1].y >= yVar;
}

// FUNCTION: 0x009E3DB0
inline int GTessellator::findElderStyle() const
{
    unsigned iVar;
    for (iVar = MaxStyle; iVar >= MinStyle; --iVar)
    {
        if (StyleCounts[iVar])
            return iVar;
    }
    return 0;
}

// FUNCTION: 0x009E3DF0
void GTessellator::perceiveStyles(const ChainPtrStorage &aetArg)
{
    unsigned iVar, jVar;

    StyleCounts[0] = 0;
    for (jVar = MinStyle; jVar <= MaxStyle; jVar++)
        StyleCounts[jVar] = 0;

    unsigned leftAboveVar = 0;
    for (iVar = 0; iVar < aetArg.size(); ++iVar)
    {
        MonoChainType *mcVar = aetArg[iVar];
        mcVar->flags &= ~VisibleChain;
        if ((mcVar->flags & EndChainFlag) == 0)
        {
            addStyles(mcVar);
            mcVar->rightAbove = findElderStyle();
            mcVar->leftAbove = leftAboveVar;
            if (leftAboveVar != mcVar->rightAbove)
            {
                mcVar->flags |= VisibleChain;
            }
            leftAboveVar = mcVar->rightAbove;
        }
    }
}

inline void GTessellator::setStyleBounds(const MonoChainType *mcArg)
{
    unsigned lsVar = mcArg->leftStyle;
    unsigned rsVar = mcArg->rightStyle;
    if (lsVar)
    {
        if (lsVar < MinStyle)
            MinStyle = lsVar;
        if (lsVar > MaxStyle)
            MaxStyle = lsVar;
    }
    if (rsVar)
    {
        if (rsVar < MinStyle)
            MinStyle = rsVar;
        if (rsVar > MaxStyle)
            MaxStyle = rsVar;
    }
}

inline GTessellator::CoordType GTessellator::calcX(const EdgeType *edgeArg, CoordType yArg) const
{
    const VertexType &lowerVar = Vertices[edgeArg->lower];
    return lowerVar.x + (yArg - lowerVar.y) * edgeArg->slope;
}

inline void GTessellator::resetMonotone(MonotoneType *mArg, unsigned styleArg)
{
    mArg->start = 0;
    mArg->lastVertex = ~0U;
    mArg->prevVertex1 = ~0U;
    mArg->prevVertex2 = ~0U;
    mArg->style = styleArg;
    mArg->lowerBase = 0;
}

inline void GTessellator::growMonotone(MonotoneType *mArg, unsigned leftArg, unsigned rightArg)
{
    if (leftArg != ~0U)
        growMonotone(mArg, leftArg | LeftMask);
    if (rightArg != ~0U)
        growMonotone(mArg, rightArg & ~LeftMask);
}

template <class ElementsArray> struct GTessBaseLineIterator
{
    typedef typename ElementsArray::ValueType ScanChainType;

    template <class BaseLineType>
    GTessBaseLineIterator(ElementsArray &e, BaseLineType *bl, ScanChainType *scanLeft)
        : Elements(e), Index(bl->firstChain), Num(bl->numChains), VertexRightmost(bl->vertexRight), Chain(scanLeft),
          VertexLeft(bl->vertexLeft), VertexRight(e[bl->firstChain].vertex), Style(bl->styleLeft), FlagFirst(true)
    {
    }

    template <class StyleFunction> bool Next(StyleFunction style)
    {
        FlagFirst = false;
        if (Num)
        {
            --Num;
            VertexLeft = VertexRight;
            Chain = &Elements[Index++];
            VertexRight = Num ? Elements[Index].vertex : VertexRightmost;
            Style = style(Chain);
            return true;
        }
        return false;
    }

    bool IsFirst() const
    {
        return FlagFirst;
    }
    bool IsLast() const
    {
        return Num == 0;
    }

    ElementsArray &Elements;
    unsigned Index;
    unsigned Num;
    unsigned VertexRightmost;
    ScanChainType *Chain;
    unsigned VertexLeft;
    unsigned VertexRight;
    unsigned Style;
    bool FlagFirst;

  private:
    void operator=(const GTessBaseLineIterator<ElementsArray> &);
};

void GTessellator::sweepScanbeam(const ChainPtrStorage &aetArg, CoordType ybArg)
{
    unsigned iVar;
    MonoChainType *mcVar;

    ChainsAbove.removeAll();
    for (iVar = 0; iVar < aetArg.size(); ++iVar)
    {
        mcVar = aetArg[iVar];
        mcVar->posScan = iVar;
        if (mcVar->flags & VisibleChain)
        {
            ScanChainType scanVar;
            scanVar.chain = mcVar;
            scanVar.monotone = 0;
            scanVar.vertex = ~0U;
            ChainsAbove.add(scanVar);
        }
    }

    unsigned belowVar = 0;
    unsigned aboveVar = 0;
    unsigned revAboveVar = ~0U;
    unsigned vertexVar;

    ScanChainType *thisBelowVar;
    ScanChainType *thisAboveVar;
    ScanChainType *leftBelowVar = 0;
    ScanChainType *leftAboveVar = 0;
    BaseLineType upperBaseVar;

    upperBaseVar.y = ybArg;
    upperBaseVar.numChains = 0;

    for (;;)
    {
        if (belowVar < ChainsBelow.size() && aboveVar < ChainsAbove.size())
        {
            thisBelowVar = &ChainsBelow[belowVar];
            thisAboveVar = &ChainsAbove[aboveVar];
            if (thisAboveVar->chain->posScan == thisBelowVar->chain->posScan)
            {
                thisBelowVar->vertex = thisAboveVar->vertex = addEventVertex(thisAboveVar->chain, ybArg, false);
                ++belowVar;
                ++aboveVar;
            }
            else if (thisAboveVar->chain->posScan < thisBelowVar->chain->posScan)
            {
                thisAboveVar->vertex = addEventVertex(thisAboveVar->chain, ybArg, true);
                ++aboveVar;
            }
            else
            {
                thisBelowVar->vertex = addEventVertex(thisBelowVar->chain, ybArg, true);
                ++belowVar;
            }
        }
        else if (aboveVar < ChainsAbove.size())
        {
            thisAboveVar = &ChainsAbove[aboveVar];
            thisAboveVar->vertex = addEventVertex(thisAboveVar->chain, ybArg, true);
            ++aboveVar;
        }
        else if (belowVar < ChainsBelow.size())
        {
            thisBelowVar = &ChainsBelow[belowVar];
            thisBelowVar->vertex = addEventVertex(thisBelowVar->chain, ybArg, true);
            ++belowVar;
        }
        else
        {
            break;
        }
    }

    belowVar = 0;
    aboveVar = 0;
    for (;;)
    {
        if (belowVar < ChainsBelow.size() && aboveVar < ChainsAbove.size())
        {
            thisBelowVar = &ChainsBelow[belowVar];
            thisAboveVar = &ChainsAbove[aboveVar];

            unsigned chainFlagVar = ChainContinuesAtScanline;
            if (thisBelowVar->vertex != thisAboveVar->vertex)
            {
                chainFlagVar = (thisAboveVar->chain->posScan < thisBelowVar->chain->posScan) ? ChainStartsAtScanline
                                                                                             : ChainEndsAtScanline;
            }

            switch (chainFlagVar)
            {
            case ChainContinuesAtScanline:

                vertexVar = thisBelowVar->vertex;
                if (vertexVar != ~0U)
                {

                    growMonotoneAndConnect(leftBelowVar, vertexVar, false);
                    growMonotoneAndConnect(leftAboveVar, vertexVar, false);

                    if (upperBaseVar.numChains)
                    {
                        connectStarting(leftBelowVar, &upperBaseVar);
                    }

                    while ((chainFlagVar = nextChainInBundle(belowVar + 1, aboveVar + 1, vertexVar)) != 0)
                    {
                        if (chainFlagVar == ChainStartsAtScanline)
                        {
                            leftAboveVar = thisAboveVar;
                            thisAboveVar = &ChainsAbove[++aboveVar];
                            startMonotone(leftAboveVar, vertexVar | LeftMask);
                            growMonotoneAndConnect(leftAboveVar, vertexVar, true);
                        }
                        else
                        {
                            leftBelowVar = thisBelowVar;
                            thisBelowVar = &ChainsBelow[++belowVar];
                            growMonotoneAndConnect(leftBelowVar, vertexVar | LeftMask, true);
                            growMonotoneAndConnect(leftBelowVar, vertexVar, true);
                        }
                    }

                    growMonotoneAndConnect(thisBelowVar, vertexVar | LeftMask, false);
                    if (thisBelowVar->chain->rightBelow == thisAboveVar->chain->rightAbove)
                    {
                        growMonotoneAndConnect(leftAboveVar, vertexVar, false);
                        thisAboveVar->monotone = thisBelowVar->monotone;
                    }
                    else
                    {

                        startMonotone(thisAboveVar, vertexVar | LeftMask);
                    }
                }
                else
                {

                    if (upperBaseVar.numChains)
                    {
                        connectStarting(leftBelowVar, &upperBaseVar);
                    }
                    thisAboveVar->monotone = thisBelowVar->monotone;
                }

                revAboveVar = aboveVar;
                leftBelowVar = thisBelowVar;
                leftAboveVar = thisAboveVar;
                ++belowVar;
                ++aboveVar;
                break;

            case ChainStartsAtScanline:

                if (leftBelowVar && leftBelowVar->monotone && VisibleStyles[leftBelowVar->monotone->style])
                {
                    if (upperBaseVar.numChains)
                    {
                        ++upperBaseVar.numChains;
                    }
                    else
                    {
                        upperBaseVar.styleLeft = thisAboveVar->chain->leftAbove;
                        upperBaseVar.firstChain = aboveVar;
                        upperBaseVar.numChains = 1;
                        upperBaseVar.leftAbove = revAboveVar;
                    }
                    if (leftAboveVar && leftAboveVar->monotone && leftAboveVar->monotone->lowerBase &&
                        leftAboveVar->monotone->lowerBase->y == ybArg)
                    {
                        leftAboveVar->monotone->lowerBase->vertexRight = thisAboveVar->vertex;
                    }
                }
                else
                {
                    growMonotoneAndConnect(leftAboveVar, thisAboveVar->vertex, true);
                    startMonotone(thisAboveVar, thisAboveVar->vertex | LeftMask);
                }
                leftAboveVar = thisAboveVar;
                ++aboveVar;
                break;

            case ChainEndsAtScanline:

                growMonotoneAndConnect(leftBelowVar, thisBelowVar->vertex, true);
                growMonotoneAndConnect(thisBelowVar, thisBelowVar->vertex | LeftMask, true);
                if (upperBaseVar.numChains)
                {
                    connectStarting(leftBelowVar, &upperBaseVar);
                }
                addPendingEnd(leftAboveVar, thisBelowVar, ybArg);
                revAboveVar = ~0U;
                leftBelowVar = thisBelowVar;
                ++belowVar;
                break;
            }
        }
        else if (aboveVar < ChainsAbove.size())
        {
            thisAboveVar = &ChainsAbove[aboveVar];
            growMonotoneAndConnect(leftAboveVar, thisAboveVar->vertex, true);
            startMonotone(thisAboveVar, thisAboveVar->vertex | LeftMask);
            leftAboveVar = thisAboveVar;
            ++aboveVar;
        }
        else if (belowVar < ChainsBelow.size())
        {
            thisBelowVar = &ChainsBelow[belowVar];
            growMonotoneAndConnect(leftBelowVar, thisBelowVar->vertex, true);
            growMonotoneAndConnect(thisBelowVar, thisBelowVar->vertex | LeftMask, true);
            if (upperBaseVar.numChains)
            {
                connectStarting(leftBelowVar, &upperBaseVar);
            }
            addPendingEnd(leftAboveVar, thisBelowVar, ybArg);
            revAboveVar = ~0U;
            leftBelowVar = thisBelowVar;
            ++belowVar;
        }
        else
        {
            break;
        }
    }

    ChainsBelow = ChainsAbove;
    for (iVar = 0; iVar < aetArg.size(); ++iVar)
    {
        mcVar = aetArg[iVar];
        mcVar->leftBelow = mcVar->leftAbove;
        mcVar->rightBelow = mcVar->rightAbove;
    }
}

inline void GTessellator::addTriangle(const TriangleType &tArg)
{
    if (tArg.v1 != tArg.v2 && tArg.v2 != tArg.v3 && tArg.v3 != tArg.v1)
    {
        Triangles.add(tArg);
    }
}

// FUNCTION: 0x009E3EB0
unsigned GTessellator::lastMonoVertex(const MonotoneType *mArg) const
{
    if (mArg->lastVertex != ~0U)
        return MonoVertices[mArg->lastVertex].vertex;
    return ~0U;
}

// FUNCTION: 0x009E3EE0
void GTessellator::removeLastMonoVertex(MonotoneType *mArg)
{
    if (mArg->lastVertex != ~0U)
    {
        if (mArg->lastVertex == MonoVertices.size() - 1)
        {
            MonoVertices.removeLast();
        }
        mArg->lastVertex = mArg->prevVertex1;
        mArg->prevVertex1 = mArg->prevVertex2;
        mArg->prevVertex2 = ~0U;
        if (mArg->lastVertex == ~0U)
        {
            mArg->start = 0;
        }
        else
        {
            MonoVertices[mArg->lastVertex].next = 0;
        }
    }
}

// FUNCTION: 0x009E3F60
unsigned GTessellator::nextChainInBundle(unsigned belowArg, unsigned aboveArg, unsigned vertexArg) const
{
    const ScanChainType *thisBelowVar = 0;
    const ScanChainType *thisAboveVar = 0;
    if (belowArg < ChainsBelow.size())
        thisBelowVar = &ChainsBelow[belowArg];
    if (aboveArg < ChainsAbove.size())
        thisAboveVar = &ChainsAbove[aboveArg];
    if (thisBelowVar && thisAboveVar && thisBelowVar->vertex == thisAboveVar->vertex)
    {
        return 0;
    }
    if (thisAboveVar && thisAboveVar->vertex == vertexArg)
    {
        return ChainStartsAtScanline;
    }
    if (thisBelowVar && thisBelowVar->vertex == vertexArg)
    {
        return ChainEndsAtScanline;
    }
    return 0;
}

// FUNCTION: 0x009E3FE0
void GTessellator::swapChains(unsigned startInArg, unsigned endInArg)
{
    unsigned iVar;
    for (iVar = startInArg; iVar < endInArg; iVar++)
    {
        const IntersectionType &inVar = Intersections[iVar];
        GAlg::SwapElements(InteriorChains[InteriorOrder[inVar.pos1]], InteriorChains[InteriorOrder[inVar.pos2]]);
        GAlg::SwapElements(InteriorOrder[inVar.pos1], InteriorOrder[inVar.pos2]);
    }
}

// FUNCTION: 0x009E4060
void GTessellator::RemoveAll()
{
    Vertices.removeAll();
    Paths.removeAll();
    Edges.removeAll();
    MonoChains.removeAll();
    MonoChainsSorted.removeAll();
    Scanbeams.removeAll();
    EventVertices.removeAll();
    Monotones.removeAll();
    MonoVertices.removeAll();
    MonoStack.removeAll();
    Triangles.removeAll();
    MinStyle = 0;
    MaxStyle = 0;
    MinX = G_TessellatorMaxCoord;
    MinY = G_TessellatorMaxCoord;
    MaxX = G_TessellatorMinCoord;
    MaxY = G_TessellatorMinCoord;
    SwapCoordinates = false;
}

// FUNCTION: 0x009E40D0
inline GTessellator::CoordType GTessellator::triangleCrossProduct(unsigned v1Arg, unsigned v2Arg, unsigned v3Arg) const
{
    return GMath2D::CrossProduct(EventVertices[v1Arg & ~LeftMask], EventVertices[v2Arg & ~LeftMask],
                                 EventVertices[v3Arg & ~LeftMask]);
}

// FUNCTION: 0x009E4150
bool GTessellator::shapeCoherent(unsigned vArg)
{

    CoordType cpVar = 0;
    bool leftVar = isLeft(vArg);

    const VertexType *l1Var = 0;
    const VertexType *l2Var = 0;
    const VertexType *r1Var = 0;
    const VertexType *r2Var = 0;
    const VertexType &verVar = EventVertices[vArg & ~LeftMask];

    if (leftVar)
    {
        if (LeftVertices.size() < 2)
            return true;
        l1Var = &EventVertices[LeftVertices[LeftVertices.size() - 2]];
        l2Var = &EventVertices[LeftVertices[LeftVertices.size() - 1]];
        cpVar = GMath2D::CrossProduct(*l1Var, *l2Var, verVar);
        if (cpVar == 0)
            return true;
        if (LeftCoherence == CoherenceUndefined)
        {
            LeftCoherence = (cpVar < 0) ? CoherenceLeftCurve : CoherenceRightCurve;
        }
        else
        {
            if ((LeftCoherence == CoherenceLeftCurve) != (cpVar < 0))
            {
                return false;
            }
        }
    }
    else
    {
        if (RightVertices.size() < 2)
            return true;
        r1Var = &EventVertices[RightVertices[RightVertices.size() - 2]];
        r2Var = &EventVertices[RightVertices[RightVertices.size() - 1]];
        cpVar = GMath2D::CrossProduct(*r1Var, *r2Var, verVar);
        if (cpVar == 0)
            return true;
        if (RightCoherence == CoherenceUndefined)
        {
            RightCoherence = (cpVar < 0) ? CoherenceLeftCurve : CoherenceRightCurve;
        }
        else
        {
            if ((RightCoherence == CoherenceLeftCurve) != (cpVar < 0))
            {
                return false;
            }
        }
    }

    if (ShapeCoherence == CoherenceUndefined)
    {
        if (LeftCoherence != CoherenceUndefined && RightCoherence != CoherenceUndefined)
        {
            Coherence_e coherencesVar[4] = {CoherenceLeftCurve, CoherencePincushion, CoherenceConvex,
                                            CoherenceRightCurve};
            unsigned cohCodeVar =
                ((LeftCoherence == CoherenceRightCurve) << 1) | (RightCoherence == CoherenceRightCurve);
            ShapeCoherence = coherencesVar[cohCodeVar];
        }
    }

    switch (ShapeCoherence)
    {
    case CoherenceConvex:
        if (leftVar)
        {
            r1Var = &EventVertices[RightVertices[RightVertices.size() - 2]];
            r2Var = &EventVertices[RightVertices[RightVertices.size() - 1]];
            if (GMath2D::CrossProduct(*r1Var, *r2Var, verVar) > 0)
            {
                return false;
            }
        }
        else
        {
            l1Var = &EventVertices[LeftVertices[LeftVertices.size() - 2]];
            l2Var = &EventVertices[LeftVertices[LeftVertices.size() - 1]];
            if (GMath2D::CrossProduct(*l1Var, *l2Var, verVar) < 0)
            {
                return false;
            }
        }
        break;

    case CoherenceLeftCurve:
        r1Var = &EventVertices[RightVertices[RightVertices.size() - 2]];
        r2Var = &EventVertices[RightVertices[RightVertices.size() - 1]];
        if (leftVar && GMath2D::CrossProduct(*r1Var, *r2Var, verVar) > 0)
        {
            return false;
        }
        break;

    case CoherenceRightCurve:
        l1Var = &EventVertices[LeftVertices[LeftVertices.size() - 2]];
        l2Var = &EventVertices[LeftVertices[LeftVertices.size() - 1]];
        if (!leftVar && GMath2D::CrossProduct(*l1Var, *l2Var, verVar) < 0)
        {
            return false;
        }
        break;

    default:
        break;
    }
    return true;
}

// FUNCTION: 0x009E4630
void GTessellator::findMaxDiameter(unsigned *pArg, unsigned *qArg) const
{
    unsigned iVar;
    unsigned p0Var = *pArg;
    unsigned q0Var = *qArg;
    unsigned p1Var = *pArg;
    unsigned q1Var = *qArg;
    unsigned nvVar = ConvexShape.size();
    CoordType dMaxVar = distanceSquare(EventVertices[ConvexShape[p0Var]], EventVertices[ConvexShape[q0Var]]);

    for (iVar = 0; iVar < nvVar; ++iVar)
    {
        unsigned p2Var = p1Var + 1;
        unsigned q2Var = q1Var + 1;

        if (p2Var >= nvVar)
            p2Var -= nvVar;
        if (q2Var >= nvVar)
            q2Var -= nvVar;

        const VertexType &vp1Var = EventVertices[ConvexShape[p1Var]];
        const VertexType &vq1Var = EventVertices[ConvexShape[q1Var]];
        const VertexType &vp2Var = EventVertices[ConvexShape[p2Var]];
        const VertexType &vq2Var = EventVertices[ConvexShape[q2Var]];

        CoordType d1Var = distanceSquare(vp2Var, vq1Var);
        CoordType d2Var = distanceSquare(vp1Var, vq2Var);
        CoordType d3Var = distanceSquare(vp2Var, vq2Var);

        CoordType dVar = d1Var;
        unsigned cVar = 0;
        if (d2Var > dVar)
        {
            dVar = d2Var;
            cVar = 1;
        }
        if (d3Var > dVar)
        {
            dVar = d3Var;
            cVar = 2;
        }

        switch (cVar)
        {
        case 0:
            p1Var = p2Var;
            break;
        case 1:
            q1Var = q2Var;
            break;
        case 2:
            p1Var = p2Var;
            q1Var = q2Var;
            ++iVar;
            break;
        }

        if (dVar > dMaxVar)
        {
            dMaxVar = dVar;
            *pArg = p1Var;
            *qArg = q1Var;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009E48F0_FUN_009E48F0.cpp
// FUNCTION: 0x009E48F0
GFxByteBufferCopy &GFxByteBufferCopy::operator=(const GFxByteBufferCopy &other)
{
    count = other.count;
    size = other.size;
    data = size ? GMemory::Alloc(size) : 0;
    if (count != 0)
        memcpy(data, other.data, count);
    return *this;
}

// FUNCTION: 0x009E4930 GPodVector<bool>::capacity
template void GPodVector<bool>::capacity(unsigned, unsigned);

// FUNCTION: 0x009E4A60 GPodBVector<GTessellator::TriangleType,10>::last

// FUNCTION: 0x009E4B60 GPodBVector<GTessellator::MonotoneType,6>::allocateBlock
template void GPodBVector<GTessellator::MonotoneType, 6>::allocateBlock(unsigned);

// FUNCTION: 0x009E4BD0 GPodBVector<GTessellator::MonoVertexType,10>::allocateBlock
template void GPodBVector<GTessellator::MonoVertexType, 10>::allocateBlock(unsigned);

// FUNCTION: 0x009E4CB0 GPodBVector<GTessellator::TriangleType,10>::allocateBlock
template void GPodBVector<GTessellator::TriangleType, 10>::allocateBlock(unsigned);

// FUNCTION: 0x009E4E50 GTessBaseLineIterator<GPodBVector<GTessellator::PendingEndType>>::Next

// FUNCTION: 0x009E5A70
void GTessellator::setupIntersections()
{
    InteriorChains = ActiveChains;
    unsigned iVar;
    for (iVar = 0; iVar < ActiveChains.size(); iVar++)
    {
        ActiveChains[iVar]->posIntr = iVar;
        InteriorOrder[iVar] = iVar;
    }
}

// FUNCTION: 0x009E5AB0
void GTessellator::optimizeDirection()
{

    enum
    {
        histSize = 64,
        minVerticesToCheckNarrowness = 2000
    };

    CoordType dxVar = MaxX - MinX;
    CoordType dyVar = MaxY - MinY;
    SwapCoordinates = false;

    if (dxVar > 0 && dyVar > 0)
    {

        if (Vertices.size() > histSize)
        {
            unsigned iVar, jVar, athIdxVar;
            HistVer.allocate(histSize + 2);
            HistHor.allocate(histSize + 2);
            HistVer.zero();
            HistHor.zero();
            CoordType kxVar = histSize / dxVar;
            CoordType kyVar = histSize / dyVar;
            for (athIdxVar = 0; athIdxVar < Paths.size(); ++athIdxVar)
            {
                const PathInfoType &athVar = Paths[athIdxVar];
                for (iVar = athVar.start + 1; (int)iVar <= athVar.end; ++iVar)
                {
                    const VertexType &v0Var = Vertices[iVar - 1];
                    const VertexType &v1Var = Vertices[iVar];
                    unsigned i1Var, i2Var;

                    i1Var = GMath2D::URound((v0Var.x - MinX) * kxVar);
                    i2Var = GMath2D::URound((v1Var.x - MinX) * kxVar);
                    if (i1Var > i2Var)
                        GAlg::SwapElements(i1Var, i2Var);
                    for (jVar = i1Var; jVar < i2Var; ++jVar)
                        ++HistHor[jVar];

                    i1Var = GMath2D::URound((v0Var.y - MinY) * kyVar);
                    i2Var = GMath2D::URound((v1Var.y - MinY) * kyVar);
                    if (i1Var > i2Var)
                        GAlg::SwapElements(i1Var, i2Var);
                    for (jVar = i1Var; jVar < i2Var; ++jVar)
                        ++HistVer[jVar];
                }
            }

            unsigned ratioHorVar = 0;
            unsigned ratioVerVar = 0;
            for (iVar = 0; iVar < histSize; iVar++)
            {
                ratioHorVar += HistHor[iVar];
                ratioVerVar += HistVer[iVar];
            }
            if (ratioHorVar < ratioVerVar)
            {
                CoordType tVar;
                for (iVar = 0; iVar < Vertices.size(); ++iVar)
                {
                    VertexType &vVar = Vertices[iVar];
                    tVar = vVar.x;
                    vVar.x = -vVar.y;
                    vVar.y = tVar;
                }
                tVar = MinX;
                MinX = -MinY;
                MinY = tVar;
                tVar = MaxX;
                MaxX = -MaxY;
                MaxY = tVar;
                tVar = MinX;
                MinX = MaxX;
                MaxX = tVar;
                SwapCoordinates = true;
            }
        }
    }
}

// FUNCTION: 0x009E5E30
void GTessellator::SortMonotonesByStyle()
{
    GAlg::QuickSort(Monotones, styleLess);
}

// FUNCTION: 0x009E6000
void GTessellator::buildEdgeList(unsigned startArg, unsigned numEdgesArg, int stepArg, unsigned leftStyleArg,
                                 unsigned rightStyleArg)
{
    EdgeType eVar;
    unsigned iVar;
    unsigned startEdgeIdxVar = Edges.size();
    for (iVar = 0; iVar < numEdgesArg; ++iVar)
    {
        eVar.lower = startArg;
        startArg += stepArg;
        eVar.upper = startArg;
        const VertexType &v1Var = Vertices[eVar.lower];
        const VertexType &v2Var = Vertices[eVar.upper];
        eVar.slope = (v2Var.x - v1Var.x) / (v2Var.y - v1Var.y);
        eVar.next = 0;
        Edges.add(eVar);
        if (iVar)
        {
            Edges[Edges.size() - 2].next = &Edges[Edges.size() - 1];
        }
    }
    MonoChainType mcVar;
    mcVar.edge = &Edges[startEdgeIdxVar];
    mcVar.ySort = 0;
    mcVar.xb = mcVar.xt = 0;
    mcVar.dir = stepArg;
    mcVar.leftStyle = leftStyleArg;
    mcVar.rightStyle = rightStyleArg;
    mcVar.leftBelow = 0;
    mcVar.leftAbove = 0;
    mcVar.rightBelow = 0;
    mcVar.rightAbove = 0;
    mcVar.flags = 0;
    mcVar.posScan = 0;
    mcVar.posIntr = ~0U;
    MonoChains.add(mcVar);
}

// FUNCTION: 0x009E61B0
void GTessellator::addPath(const GCompoundShape::SPath &athArg, int addStyleArg)
{
    if (athArg.GetNumVertices() < 2)
        return;

    unsigned iVar;
    PathInfoType pVar;

    pVar.start = Vertices.size();

    for (iVar = 0; iVar < athArg.GetNumVertices(); ++iVar)
    {
        VertexType vVar = athArg.GetVertex(iVar);
        Scanbeams.add(Vertices.size());
        Vertices.add(vVar);
        if (vVar.x < MinX)
            MinX = vVar.x;
        if (vVar.y < MinY)
            MinY = vVar.y;
        if (vVar.x > MaxX)
            MaxX = vVar.x;
        if (vVar.y > MaxY)
            MaxY = vVar.y;
    }

    pVar.end = Vertices.size() - 1;
    pVar.leftStyle = athArg.GetLeftStyle() + addStyleArg;
    pVar.rightStyle = athArg.GetRightStyle() + addStyleArg;
    Paths.add(pVar);
}

// FUNCTION: 0x009E6370
void GTessellator::decomposePath(const PathInfoType &athArg)
{
    int minVar, maxVar;
    int numEdgesVar;

    for (minVar = athArg.start; minVar < athArg.end; ++minVar)
    {

        if (forwardMin(minVar, athArg.start))
        {

            numEdgesVar = 1;
            maxVar = minVar + 1;
            while (!forwardMax(maxVar, athArg.end))
            {
                ++numEdgesVar;
                ++maxVar;
            }

            buildEdgeList(minVar, numEdgesVar, +1, athArg.leftStyle, athArg.rightStyle);
            minVar += numEdgesVar - 1;
        }
    }

    for (minVar = athArg.end; minVar > athArg.start; --minVar)
    {

        if (reverseMin(minVar, athArg.end))
        {

            numEdgesVar = 1;
            maxVar = minVar - 1;
            while (!reverseMax(maxVar, athArg.start))
            {
                ++numEdgesVar;
                --maxVar;
            }

            buildEdgeList(minVar, numEdgesVar, -1, athArg.leftStyle, athArg.rightStyle);
            minVar -= numEdgesVar - 1;
        }
    }
}

// FUNCTION: 0x009E64E0
unsigned GTessellator::nextScanbeam(CoordType ybArg, CoordType ytArg, unsigned startMcArg, unsigned numMcArg)
{
    unsigned iVar, osVar;
    MonoChainType *mcVar;
    const VertexType *lowerVar;
    const VertexType *upperVar;
    IntersectionType inVar;
    unsigned retFlagsVar = 0;

    if (numMcArg)
        retFlagsVar = InsertEdgesFlag;

    MinStyle = 0x3FFFFFFF;
    MaxStyle = 0;
    ValidChains.removeAll();
    for (iVar = 0; iVar < ActiveChains.size(); ++iVar)
    {
        mcVar = ActiveChains[iVar];

        mcVar->flags &= ~EventFlag;

        if (Vertices[mcVar->edge->upper].y == ybArg)
        {

            if (mcVar->edge->next)
            {

                mcVar->edge = mcVar->edge->next;
                lowerVar = &Vertices[mcVar->edge->lower];
                upperVar = &Vertices[mcVar->edge->upper];
                mcVar->xb = lowerVar->x;
                mcVar->xt = (upperVar->y == ytArg) ? upperVar->x : calcX(mcVar->edge, ytArg);
                setStyleBounds(mcVar);
                ValidChains.add(iVar);
            }
            else
            {

                mcVar->xb = mcVar->xt;
                mcVar->flags |= EndChainFlag;
                retFlagsVar |= RemoveEdgesFlag;
            }
            mcVar->flags |= EventFlag;
        }
        else
        {

            lowerVar = &Vertices[mcVar->edge->lower];
            upperVar = &Vertices[mcVar->edge->upper];
            mcVar->xb = mcVar->xt;
            mcVar->xt = (upperVar->y == ytArg) ? upperVar->x : calcX(mcVar->edge, ytArg);
            setStyleBounds(mcVar);
            ValidChains.add(iVar);
        }
    }

    while (numMcArg)
    {
        mcVar = MonoChainsSorted[startMcArg++];
        lowerVar = &Vertices[mcVar->edge->lower];
        upperVar = &Vertices[mcVar->edge->upper];
        mcVar->xb = lowerVar->x;
        mcVar->flags = EventFlag;
        mcVar->xt = (upperVar->y == ytArg) ? upperVar->x : calcX(mcVar->edge, ytArg);
        osVar = GAlg::UpperBound(ActiveChains, mcVar, activeChainLess);
        ActiveChains.insertAt(osVar, mcVar);
        setStyleBounds(mcVar);
        --numMcArg;
    }

    Intersections.removeAll();

    if (retFlagsVar & InsertEdgesFlag)
    {

        ValidChains.removeAll();
        for (iVar = 0; iVar < ActiveChains.size(); ++iVar)
        {
            if ((ActiveChains[iVar]->flags & EndChainFlag) == 0)
            {
                ValidChains.add(iVar);
            }
        }
    }

    CoordType heightVar = ytArg - ybArg;
    for (iVar = 1; iVar < ValidChains.size(); ++iVar)
    {
        int jVar;
        for (jVar = iVar - 1; jVar >= 0; --jVar)
        {
            MonoChainType *mc1Var = ActiveChains[ValidChains[jVar]];
            MonoChainType *mc2Var = ActiveChains[ValidChains[jVar + 1]];

            if (mc1Var->xt <= mc2Var->xt)
                break;

            if (Intersections.size() == 0)
            {
                setupIntersections();
            }

            CoordType nomVar = mc1Var->xb - mc2Var->xb;
            CoordType denVar = mc2Var->xt - mc2Var->xb - mc1Var->xt + mc1Var->xb;

            inVar.pos1 = mc1Var->posIntr;
            inVar.pos2 = mc2Var->posIntr;
            inVar.y = (denVar == 0) ? ybArg : ybArg + heightVar * nomVar / denVar;

            if (inVar.y < ybArg)
            {
                inVar.y = ybArg;
            }
            if (inVar.y > ytArg)
            {
                inVar.y = ytArg;
            }
            Intersections.add(inVar);
            GAlg::SwapElements(ActiveChains[ValidChains[jVar]], ActiveChains[ValidChains[jVar + 1]]);
        }
    }

    if (Intersections.size() > 1)
    {

        GAlg::InsertionSort(Intersections, intersectionLess);
    }

    return retFlagsVar;
}

// FUNCTION: 0x009E6AD0
inline unsigned GTessellator::addEventVertex(const VertexType &vArg)
{
    if (vArg.y > LastVertex.y || vArg.x > LastVertex.x)
    {
        EventVertices.add(LastVertex = vArg);
    }
    return EventVertices.size() - 1;
}

// FUNCTION: 0x009E6B60
inline unsigned GTessellator::addEventVertex(const MonoChainType *mcArg, CoordType ybArg, bool enforceFlagArg)
{

    if (!enforceFlagArg && mcArg->leftBelow == mcArg->leftAbove && mcArg->rightBelow == mcArg->rightAbove)
    {

        if ((mcArg->flags & EventFlag) != 0 && Vertices[mcArg->edge->lower].y == ybArg)
        {
            return addEventVertex(Vertices[mcArg->edge->lower]);
        }
        else
        {
            return ~0U;
        }
    }
    else
    {

        if (Vertices[mcArg->edge->lower].y == ybArg)
        {
            return addEventVertex(Vertices[mcArg->edge->lower]);
        }

        if ((mcArg->flags & EndChainFlag) != 0 && Vertices[mcArg->edge->upper].y == ybArg)
        {
            return addEventVertex(Vertices[mcArg->edge->upper]);
        }

        float xVar = calcX(mcArg->edge, ybArg);
        if (ybArg > LastVertex.y)
        {
            LastVertex = VertexType(xVar, ybArg);
            EventVertices.add(LastVertex);
        }
        else if (xVar - LastVertex.x > EpsilonX)
        {
            LastVertex = VertexType(xVar, ybArg);
            EventVertices.add(LastVertex);
        }
    }
    return EventVertices.size() - 1;
}

// FUNCTION: 0x009E6D30
inline void GTessellator::growMonotone(MonotoneType *mArg, unsigned vertexArg)
{
    MonoVertexType mvVar;
    mvVar.next = 0;
    mvVar.vertex = vertexArg;
    if (mArg->start == 0)
    {
        MonoVertices.add(mvVar);
        mArg->start = &MonoVertices.last();
        mArg->prevVertex2 = ~0U;
        mArg->prevVertex1 = ~0U;
        mArg->lastVertex = MonoVertices.size() - 1;
    }
    else
    {
        MonoVertexType &lastVar = MonoVertices[mArg->lastVertex];
        if (lastVar.vertex != vertexArg)
        {
            MonoVertices.add(mvVar);
            lastVar.next = &MonoVertices.last();
            mArg->prevVertex2 = mArg->prevVertex1;
            mArg->prevVertex1 = mArg->lastVertex;
            mArg->lastVertex = MonoVertices.size() - 1;
        }
    }
}

// FUNCTION: 0x009E6E40
GTessellator::MonotoneType *GTessellator::startMonotone(unsigned styleArg)
{
    MonotoneType mVar;
    resetMonotone(&mVar, styleArg);
    Monotones.add(mVar);
    return &Monotones.last();
}

// FUNCTION: 0x009E6EA0
void GTessellator::replaceMonotone(ScanChainType *scanArg, unsigned styleArg)
{
    if (VisibleStyles[styleArg])
    {
        if (scanArg->monotone == 0)
        {
            scanArg->monotone = startMonotone(styleArg);
            return;
        }
        if (scanArg->monotone->style == styleArg || scanArg->monotone->start == 0)
        {
            scanArg->monotone->style = styleArg;
            return;
        }
        MonotoneType *monotoneVar = startMonotone(styleArg);
        *monotoneVar = *scanArg->monotone;
        resetMonotone(scanArg->monotone, styleArg);
    }
}

// FUNCTION: 0x009E6F30
void GTessellator::addPendingEnd(ScanChainType *dstArg, ScanChainType *endingArg, CoordType yArg)
{
    if (dstArg && dstArg->monotone && VisibleStyles[dstArg->monotone->style])
    {
        MonotoneType *mVar = dstArg->monotone;
        if (mVar->lowerBase == 0)
        {
            BaseLineType lowerBaseVar;
            lowerBaseVar.y = yArg;
            lowerBaseVar.styleLeft = endingArg->chain->leftBelow;
            lowerBaseVar.vertexLeft = dstArg->vertex;
            lowerBaseVar.vertexRight = ~0U;
            lowerBaseVar.firstChain = PendingEnds.size();
            lowerBaseVar.numChains = 0;
            lowerBaseVar.leftAbove = ~0U;
            BaseLines.add(lowerBaseVar);
            mVar->lowerBase = &BaseLines.last();
        }
        PendingEndType peVar;
        peVar.vertex = endingArg->vertex;
        peVar.monotone = endingArg->monotone;
        PendingEnds.add(peVar);
        ++mVar->lowerBase->numChains;
    }
}

// FUNCTION: 0x009E7010
void GTessellator::connectPendingToLeft(ScanChainType *scanArg, unsigned targetVertexArg)
{
    BaseLineType *lowerBaseVar = scanArg->monotone->lowerBase;
    unsigned styleAboveVar = scanArg->monotone->style;

    scanArg->monotone->lowerBase = 0;

    PendingEndType scanLeftVar;
    scanLeftVar.vertex = lowerBaseVar->vertexLeft;
    scanLeftVar.monotone = scanArg->monotone;

    GTessBaseLineIterator<GPodBVector<PendingEndType> > itVar(PendingEnds, lowerBaseVar, &scanLeftVar);
    do
    {
        if (itVar.VertexLeft != itVar.VertexRight)
        {
            if (itVar.IsFirst())
            {
                growMonotone(scanArg->monotone, itVar.VertexRight);
                growMonotone(scanArg->monotone, targetVertexArg, targetVertexArg);
            }
            else
            {
                if (itVar.Style != styleAboveVar || itVar.Chain->monotone == 0)
                {
                    itVar.Chain->monotone = startMonotone(styleAboveVar);
                    growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
                }
                if (!itVar.IsLast())
                {
                    growMonotone(itVar.Chain->monotone, targetVertexArg, targetVertexArg);
                }
                else
                {
                    scanArg->monotone = itVar.Chain->monotone;
                    growMonotone(scanArg->monotone, targetVertexArg | LeftMask);
                }
            }
        }
    } while (itVar.Next(pendingMonotoneStyle));

    if (lowerBaseVar == &BaseLines.last())
    {
        PendingEnds.cutAt(lowerBaseVar->firstChain);
        BaseLines.removeLast();
    }
}

// FUNCTION: 0x009E7220
void GTessellator::connectPendingToRight(ScanChainType *scanArg, unsigned targetVertexArg)
{
    BaseLineType *lowerBaseVar = scanArg->monotone->lowerBase;
    unsigned styleAboveVar = scanArg->monotone->style;

    scanArg->monotone->lowerBase = 0;

    PendingEndType scanLeftVar;
    scanLeftVar.vertex = lowerBaseVar->vertexLeft;
    scanLeftVar.monotone = scanArg->monotone;

    GTessBaseLineIterator<GPodBVector<PendingEndType> > itVar(PendingEnds, lowerBaseVar, &scanLeftVar);
    growMonotone(scanArg->monotone, itVar.VertexRight);
    growMonotone(scanArg->monotone, targetVertexArg);
    while (itVar.Next(pendingMonotoneStyle))
    {
        if (itVar.VertexLeft != itVar.VertexRight)
        {
            if (itVar.Style != styleAboveVar || itVar.Chain->monotone == 0)
            {
                itVar.Chain->monotone = startMonotone(styleAboveVar);
                growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
            }
            growMonotone(itVar.Chain->monotone, targetVertexArg, targetVertexArg);
        }
    }
    if (lowerBaseVar == &BaseLines.last())
    {
        PendingEnds.cutAt(lowerBaseVar->firstChain);
        BaseLines.removeLast();
    }
}

// FUNCTION: 0x009E73F0
void GTessellator::connectStartingToLeft(ScanChainType *scanArg, BaseLineType *upperBaseArg, unsigned targetVertexArg)
{
    ScanChainType *leftAboveVar = (upperBaseArg->leftAbove == ~0U) ? scanArg : &ChainsAbove[upperBaseArg->leftAbove];

    GTessBaseLineIterator<GPodVector<ScanChainType> > itVar(ChainsAbove, upperBaseArg, scanArg);
    unsigned styleBelowVar = scanArg->monotone->style;
    MonotoneType *monotoneVar = startMonotone(0);
    *monotoneVar = *scanArg->monotone;
    resetMonotone(scanArg->monotone, styleBelowVar);

    do
    {
        if (!itVar.IsLast())
        {
            if (itVar.VertexLeft != itVar.VertexRight)
            {
                replaceMonotone(itVar.Chain, styleBelowVar);
                growMonotone(itVar.Chain->monotone, targetVertexArg, targetVertexArg);
                growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
            }
        }
        else
        {
            itVar.Chain->monotone = monotoneVar;
            growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
        }
        if (itVar.Style != styleBelowVar || itVar.Chain->monotone == 0)
        {
            if (!VisibleStyles[itVar.Style])
            {
                itVar.Chain->monotone = 0;
            }
            else
            {
                if (itVar.IsFirst())
                {
                    itVar.Chain = leftAboveVar;
                }
                replaceMonotone(itVar.Chain, itVar.Style);
                growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
            }
        }
    } while (itVar.Next(startingMonotoneStyle));
    upperBaseArg->numChains = 0;
}

// FUNCTION: 0x009E7660
void GTessellator::connectStartingToRight(ScanChainType *scanArg, BaseLineType *upperBaseArg, unsigned targetVertexArg)
{
    ScanChainType *leftAboveVar = (upperBaseArg->leftAbove == ~0U) ? scanArg : &ChainsAbove[upperBaseArg->leftAbove];

    GTessBaseLineIterator<GPodVector<ScanChainType> > itVar(ChainsAbove, upperBaseArg, scanArg);
    unsigned styleBelowVar = scanArg->monotone->style;

    do
    {
        if (itVar.IsFirst())
        {
            growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
        }
        else
        {
            if (itVar.VertexLeft != itVar.VertexRight)
            {
                replaceMonotone(itVar.Chain, styleBelowVar);
                growMonotone(itVar.Chain->monotone, targetVertexArg, targetVertexArg);
                growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
            }
        }
        if (itVar.Style != styleBelowVar || itVar.Chain->monotone == 0)
        {
            if (!VisibleStyles[itVar.Style])
            {
                itVar.Chain->monotone = 0;
            }
            else
            {
                if (itVar.IsFirst())
                {
                    itVar.Chain = leftAboveVar;
                }
                replaceMonotone(itVar.Chain, itVar.Style);
                growMonotone(itVar.Chain->monotone, itVar.VertexLeft, itVar.VertexRight);
            }
        }
    } while (itVar.Next(startingMonotoneStyle));
    upperBaseArg->numChains = 0;
}

// FUNCTION: 0x009E7870
void GTessellator::connectStartingToPending(ScanChainType *scanArg, BaseLineType *upperBaseArg)
{
    BaseLineType *lowerBaseVar = scanArg->monotone->lowerBase;
    unsigned styleBetweenVar = scanArg->monotone->style;

    scanArg->monotone->lowerBase = 0;

    PendingEndType scanLeftVar;
    scanLeftVar.vertex = lowerBaseVar->vertexLeft;
    scanLeftVar.monotone = scanArg->monotone;

    GTessBaseLineIterator<GPodBVector<PendingEndType> > itLowerVar(PendingEnds, lowerBaseVar, &scanLeftVar);

    GTessBaseLineIterator<GPodVector<ScanChainType> > itUpperVar(ChainsAbove, upperBaseArg, scanArg);
    unsigned lowerTargetVar = ~0U;
    unsigned stopNumVar = itLowerVar.Num < itUpperVar.Num;

    for (;;)
    {
        bool invalidVar = (itLowerVar.VertexLeft == itLowerVar.VertexRight &&
                           (itUpperVar.VertexLeft == ~0U || itUpperVar.VertexRight == ~0U)) ||
                          (itUpperVar.VertexLeft == itUpperVar.VertexRight &&
                           (itLowerVar.VertexLeft == ~0U || itLowerVar.VertexRight == ~0U));

        if (!invalidVar &&
            (itLowerVar.VertexLeft != itLowerVar.VertexRight || itUpperVar.VertexLeft != itUpperVar.VertexRight))
        {
            if (itLowerVar.Style != styleBetweenVar)
            {
                replaceMonotone(itLowerVar.Chain, styleBetweenVar);
                growMonotone(itLowerVar.Chain->monotone, itLowerVar.VertexLeft, itLowerVar.VertexRight);
            }
            growMonotone(itLowerVar.Chain->monotone, itUpperVar.VertexLeft, itUpperVar.VertexRight);
            itUpperVar.Chain->monotone = itLowerVar.Chain->monotone;
        }
        if (itUpperVar.Style != styleBetweenVar || itUpperVar.Chain->monotone == 0)
        {
            if (!VisibleStyles[itUpperVar.Style])
            {
                itUpperVar.Chain->monotone = 0;
            }
            else
            {
                replaceMonotone(itUpperVar.Chain, itUpperVar.Style);
                growMonotone(itUpperVar.Chain->monotone, itUpperVar.VertexLeft, itUpperVar.VertexRight);
            }
        }
        if (itLowerVar.Num == stopNumVar)
        {
            lowerTargetVar = itLowerVar.VertexLeft;
            if (itLowerVar.VertexRight != ~0U)
            {
                lowerTargetVar = itLowerVar.VertexRight;
            }
            break;
        }
        itLowerVar.Next(pendingMonotoneStyle);
        itUpperVar.Next(startingMonotoneStyle);
    }

    if (itUpperVar.Num && lowerTargetVar != ~0U)
    {
        MonotoneType *monotoneVar = 0;
        itLowerVar.Next(pendingMonotoneStyle);
        itUpperVar.Next(startingMonotoneStyle);

        if (itLowerVar.Chain->monotone && itLowerVar.Chain->monotone->style == styleBetweenVar)
        {
            monotoneVar = startMonotone(styleBetweenVar);
            *monotoneVar = *itLowerVar.Chain->monotone;
            resetMonotone(itLowerVar.Chain->monotone, styleBetweenVar);
        }

        do
        {
            if (itUpperVar.IsLast())
            {
                itUpperVar.Chain->monotone = monotoneVar;
                if (itUpperVar.Chain->monotone == 0)
                {
                    itUpperVar.Chain->monotone = startMonotone(styleBetweenVar);
                    growMonotone(itUpperVar.Chain->monotone, itLowerVar.VertexLeft, itLowerVar.VertexRight);
                }
                growMonotone(itUpperVar.Chain->monotone, itUpperVar.VertexLeft, itUpperVar.VertexRight);
            }
            else
            {
                if (itUpperVar.VertexLeft != itUpperVar.VertexRight)
                {
                    replaceMonotone(itUpperVar.Chain, styleBetweenVar);
                    growMonotone(itUpperVar.Chain->monotone, lowerTargetVar, lowerTargetVar);
                    growMonotone(itUpperVar.Chain->monotone, itUpperVar.VertexLeft, itUpperVar.VertexRight);
                }
            }
            if (itUpperVar.Style != styleBetweenVar || itUpperVar.Chain->monotone == 0)
            {
                if (!VisibleStyles[itUpperVar.Style])
                {
                    itUpperVar.Chain->monotone = 0;
                }
                else
                {
                    replaceMonotone(itUpperVar.Chain, itUpperVar.Style);
                    growMonotone(itUpperVar.Chain->monotone, itUpperVar.VertexLeft, itUpperVar.VertexRight);
                }
            }
        } while (itUpperVar.Next(startingMonotoneStyle));
    }

    if (lowerBaseVar == &BaseLines.last())
    {
        PendingEnds.cutAt(lowerBaseVar->firstChain);
        BaseLines.removeLast();
    }
    upperBaseArg->numChains = 0;
}

// FUNCTION: 0x009E7E90
void GTessellator::connectStarting(ScanChainType *scanArg, BaseLineType *upperBaseArg)
{
    if (scanArg && scanArg->monotone)
    {
        unsigned iVar;
        unsigned targetVertexVar = lastMonoVertex(scanArg->monotone);

        upperBaseArg->vertexLeft = ~0U;
        upperBaseArg->vertexRight = ~0U;
        for (iVar = 0; iVar < 2; iVar++)
        {
            if (targetVertexVar == ~0U || EventVertices[targetVertexVar & ~LeftMask].y < upperBaseArg->y)
            {
                break;
            }
            if (targetVertexVar & LeftMask)
            {
                upperBaseArg->vertexLeft = targetVertexVar & ~LeftMask;
            }
            else
            {
                upperBaseArg->vertexRight = targetVertexVar;
            }
            removeLastMonoVertex(scanArg->monotone);
            targetVertexVar = lastMonoVertex(scanArg->monotone);
        }

        if (scanArg->monotone->lowerBase)
        {
            connectStartingToPending(scanArg, upperBaseArg);
            return;
        }

        if (targetVertexVar == ~0U)
        {

            if (upperBaseArg->vertexRight != ~0U)
            {
                targetVertexVar = upperBaseArg->vertexRight;
                upperBaseArg->vertexRight = ~0U;
                growMonotone(scanArg->monotone, targetVertexVar);
            }
            else if (upperBaseArg->vertexLeft != ~0U)
            {
                targetVertexVar = upperBaseArg->vertexLeft;
                upperBaseArg->vertexLeft = ~0U;
                growMonotone(scanArg->monotone, targetVertexVar);
            }
        }

        if (targetVertexVar & LeftMask)
        {
            connectStartingToLeft(scanArg, upperBaseArg, targetVertexVar & ~LeftMask);
        }
        else
        {
            connectStartingToRight(scanArg, upperBaseArg, targetVertexVar);
        }
    }
    upperBaseArg->numChains = 0;
}

// FUNCTION: 0x009E7FD0
void GTessellator::AddShape(const GCompoundShape &shapeArg, int addStyleArg)
{
    unsigned iVar;
    for (iVar = 0; iVar < shapeArg.GetNumPaths(); ++iVar)
    {
        const GCompoundShape::SPath &athVar = shapeArg.GetPath(iVar);
        unsigned lsVar = athVar.GetLeftStyle() + addStyleArg;
        unsigned rsVar = athVar.GetRightStyle() + addStyleArg;
        if (lsVar != rsVar)
        {
            addPath(athVar, addStyleArg);
            if (lsVar > MaxStyle)
                MaxStyle = lsVar;
            if (rsVar > MaxStyle)
                MaxStyle = rsVar;
        }
    }
}

// FUNCTION: 0x009E8050
void GTessellator::prepareChainsAndScanbeams()
{

    CmpScanbeams cmpVar(Vertices);
    GAlg::QuickSort(Scanbeams, cmpVar);

    CoordType c1Var;
    CoordType c2Var;
    c1Var = (MinX < 0) ? -MinX : MinX;
    c2Var = (MaxX < 0) ? -MaxX : MaxX;
    EpsilonX = G_TessellatorEpsilon * ((c2Var > c1Var) ? c2Var : c1Var);

    c1Var = (MinY < 0) ? -MinY : MinY;
    c2Var = (MaxY < 0) ? -MaxY : MaxY;
    EpsilonY = G_TessellatorEpsilon * ((c2Var > c1Var) ? c2Var : c1Var);

    CoordType y1Var = G_TessellatorMinCoord;

    unsigned iVar, jVar;
    for (iVar = jVar = 0; iVar < Scanbeams.size(); ++iVar)
    {
        VertexType &v2Var = Vertices[Scanbeams[iVar]];
        if (v2Var.y - y1Var > EpsilonY)
        {
            Scanbeams[jVar++] = Scanbeams[iVar];
            y1Var = v2Var.y;
        }
        else
        {
            v2Var.y = y1Var;
        }
    }
    Scanbeams.cutAt(jVar);

    for (iVar = 0; iVar < Paths.size(); ++iVar)
    {
        decomposePath(Paths[iVar]);
    }

    MonoChainsSorted.allocate(MonoChains.size(), 32);
    for (iVar = 0; iVar < MonoChains.size(); ++iVar)
    {
        MonoChainType *mcVar = &MonoChains[iVar];
        mcVar->ySort = Vertices[mcVar->edge->lower].y;
        MonoChainsSorted[iVar] = mcVar;
    }
    GAlg::QuickSort(MonoChainsSorted, monoChainLess);
}

// FUNCTION: 0x009E82D0
void GTessellator::triangulateCoherentCurve()
{
    TriangleType t1Var, t2Var;
    unsigned lastLeftVar = 1;
    unsigned lastRightVar = 1;

    t1Var.v1 = LeftVertices[0];
    t1Var.v2 = RightVertices[1];
    t1Var.v3 = LeftVertices[1];
    addTriangle(t1Var);

    unsigned topLeftVar = LeftVertices.size() - 1;
    unsigned topRightVar = RightVertices.size() - 1;

    while (lastLeftVar < topLeftVar || lastRightVar < topRightVar)
    {
        if (lastLeftVar < topLeftVar && lastRightVar < topRightVar)
        {
            t1Var.v1 = LeftVertices[lastLeftVar];
            t1Var.v2 = RightVertices[lastRightVar];
            t1Var.v3 = LeftVertices[lastLeftVar + 1];

            t2Var.v1 = LeftVertices[lastLeftVar];
            t2Var.v2 = RightVertices[lastRightVar];
            t2Var.v3 = RightVertices[lastRightVar + 1];

            const VertexType &v1Var = EventVertices[t1Var.v1];
            const VertexType &v2Var = EventVertices[t1Var.v2];
            const VertexType &v3Var = EventVertices[t1Var.v3];
            const VertexType &v4Var = EventVertices[t2Var.v3];

            bool t1ValidVar = GMath2D::CrossProduct(v1Var, v2Var, v3Var) <= 0;
            bool t2ValidVar = GMath2D::CrossProduct(v1Var, v2Var, v4Var) <= 0;

            if (t1ValidVar && t2ValidVar)
            {
                t1ValidVar = GMath2D::CrossProduct(v2Var, v4Var, v3Var) <= 0;
                t2ValidVar = GMath2D::CrossProduct(v1Var, v3Var, v4Var) >= 0;
            }

            if (t1ValidVar && t2ValidVar)
            {
                if (distanceSquare(v2Var, v3Var) < distanceSquare(v1Var, v4Var))
                {
                    addTriangle(t1Var);
                    ++lastLeftVar;
                }
                else
                {
                    addTriangle(t2Var);
                    ++lastRightVar;
                }
            }
            else if (t1ValidVar)
            {
                addTriangle(t1Var);
                ++lastLeftVar;
            }
            else
            {
                addTriangle(t2Var);
                ++lastRightVar;
            }
        }
        else if (lastLeftVar < topLeftVar)
        {
            t1Var.v1 = LeftVertices[lastLeftVar];
            t1Var.v2 = RightVertices[lastRightVar];
            t1Var.v3 = LeftVertices[++lastLeftVar];
            addTriangle(t1Var);
        }
        else
        {
            t1Var.v1 = LeftVertices[lastLeftVar];
            t1Var.v2 = RightVertices[lastRightVar];
            t1Var.v3 = RightVertices[++lastRightVar];
            addTriangle(t1Var);
        }
    }
}

// FUNCTION: 0x009E8790
void GTessellator::triangulateConvexShape()
{
    TriangleType t1Var, t2Var;
    unsigned lastLeftVar;
    unsigned lastRightVar;

    ConvexShape.removeAll();
    unsigned iVar;
    unsigned pVar = 0;
    for (iVar = 0; iVar < RightVertices.size(); ++iVar)
    {
        ConvexShape.add(RightVertices[iVar]);
    }

    unsigned qVar = ConvexShape.size() - 1;
    if (EventVertices[LeftVertices.last()].y > EventVertices[ConvexShape[qVar]].y)
    {
        ++qVar;
    }

    for (iVar = LeftVertices.size() - 1; iVar; --iVar)
    {
        ConvexShape.add(LeftVertices[iVar]);
    }

    if (LeftVertices[0] != RightVertices[0])
    {
        ConvexShape.add(LeftVertices[0]);
    }

    findMaxDiameter(&pVar, &qVar);

    unsigned nvVar = ConvexShape.size();

    lastLeftVar = (pVar + nvVar - 1) % nvVar;
    lastRightVar = (pVar + 1) % nvVar;

    t1Var.v1 = ConvexShape[pVar];
    t1Var.v2 = ConvexShape[lastRightVar];
    t1Var.v3 = ConvexShape[lastLeftVar];
    addTriangle(t1Var);

    unsigned nextLeftVar;
    unsigned nextRightVar;
    while (lastLeftVar != qVar || lastRightVar != qVar)
    {
        if (lastLeftVar != qVar && lastRightVar != qVar)
        {
            nextLeftVar = (lastLeftVar + nvVar - 1) % nvVar;
            nextRightVar = (lastRightVar + 1) % nvVar;

            t1Var.v1 = ConvexShape[lastLeftVar];
            t1Var.v2 = ConvexShape[lastRightVar];
            t1Var.v3 = ConvexShape[nextLeftVar];

            t2Var.v1 = ConvexShape[lastLeftVar];
            t2Var.v2 = ConvexShape[lastRightVar];
            t2Var.v3 = ConvexShape[nextRightVar];

            const VertexType &v1Var = EventVertices[t1Var.v1];
            const VertexType &v2Var = EventVertices[t1Var.v2];
            const VertexType &v3Var = EventVertices[t1Var.v3];
            const VertexType &v4Var = EventVertices[t2Var.v3];

            if (distanceSquare(v2Var, v3Var) < distanceSquare(v1Var, v4Var))
            {
                addTriangle(t1Var);
                lastLeftVar = nextLeftVar;
            }
            else
            {
                addTriangle(t2Var);
                lastRightVar = nextRightVar;
            }
        }
        else if (lastLeftVar != qVar)
        {
            nextLeftVar = (lastLeftVar + nvVar - 1) % nvVar;
            t1Var.v1 = ConvexShape[lastLeftVar];
            t1Var.v2 = ConvexShape[lastRightVar];
            t1Var.v3 = ConvexShape[nextLeftVar];
            addTriangle(t1Var);
            lastLeftVar = nextLeftVar;
        }
        else
        {
            nextRightVar = (lastRightVar + 1) % nvVar;
            t1Var.v1 = ConvexShape[lastLeftVar];
            t1Var.v2 = ConvexShape[lastRightVar];
            t1Var.v3 = ConvexShape[nextRightVar];
            addTriangle(t1Var);
            lastRightVar = nextRightVar;
        }
    }
}

// FUNCTION: 0x009E8FA0
void GTessellator::processCoherentShape()
{
    if (ShapeCoherence == CoherenceLeftCurve || ShapeCoherence == CoherenceRightCurve)
    {
        triangulateCoherentCurve();
    }
    else if (ShapeCoherence == CoherenceConvex)
    {
        triangulateConvexShape();
    }
}

// FUNCTION: 0x009E8FC0
void GTessellator::createCoherentNucleus(unsigned v1Arg, unsigned v2Arg, unsigned v3Arg)
{
    bool left1Var = isLeft(v1Arg);
    bool left2Var = isLeft(v2Arg);

    v1Arg &= ~LeftMask;
    v2Arg &= ~LeftMask;
    v3Arg &= ~LeftMask;

    if (left1Var == left2Var)
    {
        LeftVertices.add(v2Arg);
        RightVertices.add(v2Arg);
        if (left1Var)
        {
            LeftVertices.add(v1Arg);
            RightVertices.add(v3Arg);
        }
        else
        {
            RightVertices.add(v1Arg);
            LeftVertices.add(v3Arg);
        }
    }
    else
    {
        LeftVertices.add(v3Arg);
        RightVertices.add(v3Arg);
        if (left1Var)
        {
            LeftVertices.add(v1Arg);
            RightVertices.add(v2Arg);
        }
        else
        {
            RightVertices.add(v1Arg);
            LeftVertices.add(v2Arg);
        }
    }
}

// FUNCTION: 0x009E9240
void GTessellator::addTriangle(unsigned v1Arg, unsigned v2Arg, unsigned v3Arg)
{
    TriangleType t2Var;
    t2Var.v1 = v1Arg & ~LeftMask;
    t2Var.v2 = v2Arg & ~LeftMask;
    t2Var.v3 = v3Arg & ~LeftMask;
    if (t2Var.v1 != t2Var.v2 && t2Var.v2 != t2Var.v3 && t2Var.v3 != t2Var.v1)
    {

        if (OptimizeCoherence)
        {
            if (Triangles.size() == TrianglesCutOff)
            {
                createCoherentNucleus(v1Arg, v2Arg, v3Arg);
            }
            else
            {
                const TriangleType &t1Var = Triangles.last();
                bool triangleCoherentVar =
                    (t1Var.v2 == t2Var.v2 && t1Var.v1 == t2Var.v3) || (t1Var.v3 == t2Var.v3 && t1Var.v1 == t2Var.v2);
                if (triangleCoherentVar && shapeCoherent(v1Arg))
                {
                    if (isLeft(v1Arg))
                        LeftVertices.add(t2Var.v1);
                    else
                        RightVertices.add(t2Var.v1);
                }
                else
                {
                    if (LeftVertices.size() > 3 && RightVertices.size() > 3 && ShapeCoherence > CoherencePincushion)
                    {
                        Triangles.cutAt(TrianglesCutOff);
                        processCoherentShape();
                    }
                    LeftVertices.removeAll();
                    RightVertices.removeAll();
                    TrianglesCutOff = Triangles.size();
                    ShapeCoherence = CoherenceUndefined;
                    LeftCoherence = CoherenceUndefined;
                    RightCoherence = CoherenceUndefined;
                    createCoherentNucleus(v1Arg, v2Arg, v3Arg);
                }
            }
        }
        Triangles.add(t2Var);
    }
}

// FUNCTION: 0x009E93A0
inline bool GTessellator::addTrianglePilot(unsigned v1Arg, unsigned v2Arg, unsigned v3Arg)
{
    TriangleType tVar;
    tVar.v1 = v1Arg & ~LeftMask;
    tVar.v2 = v2Arg & ~LeftMask;
    tVar.v3 = v3Arg & ~LeftMask;
    CoordType cpVar = triangleCrossProduct(v1Arg, v2Arg, v3Arg);
    if (cpVar != 0)
    {
        if (cpVar > 0)
            return false;
        Triangles.add(tVar);
    }
    return true;
}

// FUNCTION: 0x009E9440
bool GTessellator::triangulateMonotonePilot(unsigned idxArg)
{
    Triangles.removeAll();
    LeftVertices.removeAll();
    RightVertices.removeAll();
    TrianglesCutOff = 0;
    ShapeCoherence = CoherenceUndefined;
    LeftCoherence = CoherenceUndefined;
    RightCoherence = CoherenceUndefined;

    const MonotoneType &monotoneVar = Monotones[idxArg];
    const MonoVertexType *vertexVar = monotoneVar.start;

    if (vertexVar == 0)
        return true;

    bool convexVar = true;
    const VertexType *vl1Var = &EventVertices[vertexVar->vertex & ~LeftMask];
    const VertexType *vl2Var = vl1Var;
    const VertexType *vr1Var = vl1Var;
    const VertexType *vr2Var = vl1Var;
    const VertexType *v3Var;
    while (vertexVar)
    {
        if (isLeft(vertexVar->vertex))
        {
            LeftVertices.add(vertexVar->vertex & ~LeftMask);
            if (convexVar)
            {
                v3Var = &EventVertices[vertexVar->vertex & ~LeftMask];
                if (GMath2D::CrossProduct(*vl1Var, *vl2Var, *v3Var) < 0)
                {
                    convexVar = false;
                }
                vl1Var = vl2Var;
                vl2Var = v3Var;
            }
        }
        else
        {
            RightVertices.add(vertexVar->vertex);
            if (convexVar)
            {
                v3Var = &EventVertices[vertexVar->vertex];
                if (GMath2D::CrossProduct(*vr1Var, *vr2Var, *v3Var) > 0)
                {
                    convexVar = false;
                }
                vr1Var = vr2Var;
                vr2Var = v3Var;
            }
        }
        vertexVar = vertexVar->next;
    }

    if (LeftVertices.size() < 2 || RightVertices.size() < 2)
    {
        return false;
    }

    if (convexVar)
    {
        triangulateConvexShape();
        return true;
    }

    unsigned iLeftVar = 1;
    unsigned iRightVar = LeftVertices[0] == RightVertices[0];

    MonoStack.removeAll();
    MonoStack.add(LeftVertices[0] | LeftMask);

    if (LeftVertices[iLeftVar] < RightVertices[iRightVar])
    {
        MonoStack.add(LeftVertices[iLeftVar++] | LeftMask);
    }
    else
    {
        MonoStack.add(RightVertices[iRightVar++]);
    }

    unsigned p1Var, p2Var;
    unsigned topLeftVar = LeftVertices.size();
    unsigned topRightVar = RightVertices.size();
    TriangleType t1Var, t2Var;

    while (iLeftVar < topLeftVar || iRightVar < topRightVar)
    {
        unsigned topStripVar = ~0U;
        if (iLeftVar < topLeftVar && iRightVar < topRightVar)
        {
            if (iRightVar == 0)
            {
                if (LeftVertices[iLeftVar] < RightVertices[iRightVar])
                {
                    topStripVar = LeftVertices[iLeftVar++] | LeftMask;
                }
                else
                {
                    topStripVar = RightVertices[iRightVar++];
                }
            }
            else
            {
                t1Var.v1 = LeftVertices[iLeftVar - 1];
                t1Var.v2 = RightVertices[iRightVar - 1];
                t1Var.v3 = LeftVertices[iLeftVar];

                t2Var.v1 = LeftVertices[iLeftVar - 1];
                t2Var.v2 = RightVertices[iRightVar - 1];
                t2Var.v3 = RightVertices[iRightVar];

                const VertexType &v1Var = EventVertices[t1Var.v1];
                const VertexType &v2Var = EventVertices[t1Var.v2];
                const VertexType &v3Var = EventVertices[t1Var.v3];
                const VertexType &v4Var = EventVertices[t2Var.v3];

                bool t1ValidVar = GMath2D::CrossProduct(v1Var, v2Var, v3Var) <= 0;
                bool t2ValidVar = GMath2D::CrossProduct(v1Var, v2Var, v4Var) <= 0;

                if (t1ValidVar && t2ValidVar)
                {
                    t1ValidVar = GMath2D::CrossProduct(v2Var, v4Var, v3Var) <= 0;
                    t2ValidVar = GMath2D::CrossProduct(v1Var, v3Var, v4Var) >= 0;
                }

                if (t1ValidVar && t2ValidVar)
                {
                    if (distanceSquare(v2Var, v3Var) < distanceSquare(v1Var, v4Var))
                    {
                        topStripVar = LeftVertices[iLeftVar++] | LeftMask;
                    }
                    else
                    {
                        topStripVar = RightVertices[iRightVar++];
                    }
                }
                else if (t1ValidVar)
                {
                    topStripVar = LeftVertices[iLeftVar++] | LeftMask;
                }
                else if (t2ValidVar)
                {
                    topStripVar = RightVertices[iRightVar++];
                }
                else
                {
                    return false;
                }
            }
        }
        else if (iLeftVar < topLeftVar)
        {
            topStripVar = LeftVertices[iLeftVar++] | LeftMask;
        }
        else
        {
            topStripVar = RightVertices[iRightVar++];
        }

        unsigned topStackVar = MonoStack.last();
        if (isLeft(topStripVar) != isLeft(topStackVar))
        {
            while (MonoStack.size() > 1)
            {
                p1Var = MonoStack.last();
                MonoStack.removeLast();
                if (isLeft(topStripVar))
                {
                    if (!addTrianglePilot(topStripVar, MonoStack.last(), p1Var))
                        return false;
                }
                else
                {
                    if (!addTrianglePilot(topStripVar, p1Var, MonoStack.last()))
                        return false;
                }
            }
            MonoStack.removeLast();
            MonoStack.add(topStackVar);
            MonoStack.add(topStripVar);
        }
        else
        {
            while (MonoStack.size() > 1)
            {
                p1Var = MonoStack[MonoStack.size() - 1];
                p2Var = MonoStack[MonoStack.size() - 2];
                CoordType cpVar = triangleCrossProduct(topStripVar, p1Var, p2Var);
                if ((cpVar < 0) != isLeft(p1Var))
                    break;
                if (isLeft(p1Var))
                {
                    if (!addTrianglePilot(topStripVar, p1Var, p2Var))
                        return false;
                }
                else
                {
                    if (!addTrianglePilot(topStripVar, p2Var, p1Var))
                        return false;
                }
                MonoStack.removeLast();
            }
            MonoStack.add(topStripVar);
        }
    }

    unsigned lastQueuePointVar = LeftVertices.last();
    while (MonoStack.size() > 1)
    {
        p1Var = MonoStack.last();
        MonoStack.removeLast();
        if (isLeft(p1Var))
        {
            if (!addTrianglePilot(lastQueuePointVar, p1Var, MonoStack.last()))
                return false;
        }
        else
        {
            if (!addTrianglePilot(lastQueuePointVar, MonoStack.last(), p1Var))
                return false;
        }
    }
    return true;
}

// FUNCTION: 0x009E9CC0
void GTessellator::triangulateMonotoneRegular(unsigned idxArg)
{

    Triangles.removeAll();
    LeftVertices.removeAll();
    RightVertices.removeAll();
    TrianglesCutOff = 0;
    ShapeCoherence = CoherenceUndefined;
    LeftCoherence = CoherenceUndefined;
    RightCoherence = CoherenceUndefined;

    const MonotoneType &monotoneVar = Monotones[idxArg];
    const MonoVertexType *vertexVar = monotoneVar.start;

    if (vertexVar == 0 || vertexVar->next == 0 || vertexVar->next->next == 0)
        return;

    MonoStack.removeAll();
    MonoStack.add(vertexVar->vertex);
    vertexVar = vertexVar->next;
    MonoStack.add(vertexVar->vertex);
    vertexVar = vertexVar->next;

    unsigned p1Var, p2Var;
    while (vertexVar->next)
    {
        unsigned topStripVar = vertexVar->vertex;
        unsigned topStackVar = MonoStack.last();

        if (isLeft(topStripVar) != isLeft(topStackVar))
        {
            while (MonoStack.size() > 1)
            {
                p1Var = MonoStack.last();
                MonoStack.removeLast();
                if (isLeft(topStripVar))
                    addTriangle(topStripVar, MonoStack.last(), p1Var);
                else
                    addTriangle(topStripVar, p1Var, MonoStack.last());
            }
            MonoStack.removeLast();
            MonoStack.add(topStackVar);
            MonoStack.add(topStripVar);
        }
        else
        {
            while (MonoStack.size() > 1)
            {
                p1Var = MonoStack[MonoStack.size() - 1];
                p2Var = MonoStack[MonoStack.size() - 2];
                CoordType cpVar = triangleCrossProduct(topStripVar, p1Var, p2Var);
                if ((cpVar < 0) != isLeft(p1Var))
                    break;
                if (isLeft(p1Var))
                    addTriangle(topStripVar, p1Var, p2Var);
                else
                    addTriangle(topStripVar, p2Var, p1Var);
                MonoStack.removeLast();
            }
            MonoStack.add(topStripVar);
        }
        vertexVar = vertexVar->next;
    }

    unsigned lastQueuePointVar = vertexVar->vertex;
    while (MonoStack.size() > 1)
    {
        p1Var = MonoStack.last();
        MonoStack.removeLast();
        if (isLeft(p1Var))
            addTriangle(lastQueuePointVar, p1Var, MonoStack.last());
        else
            addTriangle(lastQueuePointVar, MonoStack.last(), p1Var);
    }

    if (LeftVertices.size() > 3 && RightVertices.size() > 3 && ShapeCoherence > CoherencePincushion)
    {
        Triangles.cutAt(TrianglesCutOff);
        processCoherentShape();
    }
}

// FUNCTION: 0x009E9FE0
void GTessellator::TriangulateMonotone(unsigned idxArg)
{
    if (!PilotTriangulation || !triangulateMonotonePilot(idxArg))
    {
        triangulateMonotoneRegular(idxArg);
    }
}

// FUNCTION: 0x009EA010
inline void GTessellator::growMonotoneAndConnect(ScanChainType *scanArg, unsigned vertexArg, bool)

{
    if (scanArg && scanArg->monotone)
    {
        MonotoneType *mVar = scanArg->monotone;
        if (mVar->lowerBase)
        {
            if (mVar->lowerBase->y == EventVertices[vertexArg & ~LeftMask].y)
            {
                mVar->lowerBase->vertexRight = vertexArg & ~LeftMask;
            }
            else
            {
                if (vertexArg & LeftMask)
                    connectPendingToLeft(scanArg, vertexArg);
                else
                    connectPendingToRight(scanArg, vertexArg);
            }
        }
        else
        {
            growMonotone(mVar, vertexArg);
        }
    }
}

// FUNCTION: 0x009EA0A0
void GTessellator::startMonotone(ScanChainType *scanArg, unsigned vertexArg)
{
    scanArg->monotone = 0;
    if (VisibleStyles[scanArg->chain->rightAbove])
    {
        scanArg->monotone = startMonotone(scanArg->chain->rightAbove);
        growMonotoneAndConnect(scanArg, vertexArg, true);
    }
}

// FUNCTION: 0x009EA0E0 GTessellator::sweepScanbeam

// FUNCTION: 0x009EA910
void GTessellator::processInterior(CoordType ybArg, CoordType yTopArg, unsigned erceiveFlagArg)
{

    unsigned startInVar = 0;
    unsigned endInVar = 0;
    const IntersectionType *inVar;
    CoordType ytVar = ybArg;

    while (endInVar < Intersections.size())
    {
        inVar = &Intersections[endInVar];
        ytVar = inVar->y;
        if (ytVar > ybArg)
            break;
        erceiveFlagArg = 1;
        ++endInVar;
    }
    swapChains(startInVar, endInVar);

    if (erceiveFlagArg)
    {
        perceiveStyles(InteriorChains);
    }

    while (endInVar < Intersections.size())
    {
        CoordType yt2Var = ytVar;
        startInVar = endInVar;
        while (endInVar < Intersections.size())
        {
            inVar = &Intersections[endInVar];
            yt2Var = inVar->y;
            if (yt2Var > ytVar)
                break;
            ++endInVar;
        }
        perceiveStyles(InteriorChains);
        sweepScanbeam(InteriorChains, ybArg);
        swapChains(startInVar, endInVar);
        ybArg = ytVar;
        ytVar = yt2Var;
    }

    perceiveStyles(ActiveChains);

    if (ytVar < yTopArg)
    {
        sweepScanbeam(ActiveChains, ytVar);
    }
}

// FUNCTION: 0x009EAC40
void GTessellator::Monotonize()
{
    if (Scanbeams.size() == 0)
        return;

    StyleCounts.allocate(MaxStyle + 1, 32);
    SetStyleVisibility(MaxStyle + 1, true);

    LastVertex.x = G_TessellatorMinCoord;
    LastVertex.y = G_TessellatorMinCoord;

    if (OptimizeDirection)
    {
        optimizeDirection();
    }
    prepareChainsAndScanbeams();

    unsigned sbVar = 0;
    unsigned mcVar = 0;
    CoordType ybVar, ytVar;

    ActiveChains.capacity(MonoChains.size(), 32);
    InteriorChains.capacity(MonoChains.size(), 32);
    ValidChains.capacity(MonoChains.size(), 32);
    InteriorOrder.allocate(MonoChains.size(), 32);
    ChainsBelow.capacity(MonoChains.size(), 32);
    ChainsAbove.capacity(MonoChains.size(), 32);

    BaseLines.removeAll();
    PendingEnds.removeAll();

    ybVar = ytVar = Vertices[Scanbeams[0]].y;

    while (sbVar < Scanbeams.size())
    {
        if (++sbVar < Scanbeams.size())
        {
            ytVar = Vertices[Scanbeams[sbVar]].y;
        }

        unsigned startMcVar = mcVar;
        while (mcVar < MonoChainsSorted.size() && MonoChainsSorted[mcVar]->ySort <= ybVar)
            ++mcVar;

        unsigned flagsVar = nextScanbeam(ybVar, ytVar, startMcVar, mcVar - startMcVar);

        if (Intersections.size())
        {
            processInterior(ybVar, ytVar, flagsVar);
        }
        else
        {
            if (flagsVar)
            {
                perceiveStyles(ActiveChains);
            }
            sweepScanbeam(ActiveChains, ybVar);
        }

        if (flagsVar & RemoveEdgesFlag)
        {
            unsigned iVar, osVar;
            for (iVar = osVar = 0; iVar < ActiveChains.size(); ++iVar)
            {
                MonoChainType *mcVar = ActiveChains[iVar];
                if ((mcVar->flags & EndChainFlag) == 0)
                {
                    ActiveChains[osVar++] = mcVar;
                }
            }
            ActiveChains.cutAt(osVar);
        }
        ybVar = ytVar;
    }

    if (SwapCoordinates)
    {
        unsigned iVar;
        for (iVar = 0; iVar < EventVertices.size(); ++iVar)
        {
            VertexType &vVar = EventVertices[iVar];
            CoordType tVar = vVar.y;
            vVar.y = -vVar.x;
            vVar.x = tVar;
        }
    }
}

// FUNCTION: 0x009EAFF0
void GTessellator::Monotonize(const GCompoundShape &shapeArg, int addStyleArg)
{

    RemoveAll();
    AddShape(shapeArg, addStyleArg);
    Monotonize();
}

#endif

// Sets an indexed byte, filling gaps with ones and clearing byte zero on first
// growth past it.
// From src/ThirdParty_Scaleform/0x009E59A0_FUN_009E59A0.cpp
// FUNCTION: 0x009E59A0
void GTessellator::SetStyleVisibility(unsigned style, bool visible)
{
    unsigned oldSize = VisibleStyles.size();
    if (style >= VisibleStyles.size())
    {
        if (style >= VisibleStyles.capacity())
        {
            GPodVector<bool> t(VisibleStyles);
            VisibleStyles.capacity(style + 1, 32);
            unsigned i;
            for (i = 0; i < t.size(); i++)
                VisibleStyles.add(t[i]);
        }
        for (unsigned i = VisibleStyles.size(); i <= style; i++)
            VisibleStyles.add(true);
    }
    VisibleStyles[style] = visible;
    if (oldSize == 0 && style > 0)
        VisibleStyles[0] = false;
}
