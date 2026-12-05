// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GStrokerAA.h"

// FUNCTION: 0x009ECBB0 GStrokerAA::JoinParamType::JoinParamType

// FUNCTION: 0x009ECCD0
bool GStrokerAA::MitersIntersect(GCoordType axArg, GCoordType ayArg, GCoordType bxArg, GCoordType byArg,
                                 GCoordType cxArg, GCoordType cyArg, GCoordType dxArg, GCoordType dyArg,
                                 GCoordType epsilonArg)
{
    GCoordType naVar = (ayArg - cyArg) * (dxArg - cxArg) - (axArg - cxArg) * (dyArg - cyArg);
    GCoordType nbVar = (bxArg - axArg) * (ayArg - cyArg) - (byArg - ayArg) * (axArg - cxArg);
    GCoordType denVar = (bxArg - axArg) * (dyArg - cyArg) - (byArg - ayArg) * (dxArg - cxArg);
    if (fabsf(denVar) < epsilonArg)
    {
        return true;
    }
    GCoordType uaVar = naVar / denVar;
    GCoordType ubVar = nbVar / denVar;
    return uaVar >= 0 && uaVar <= 1 && ubVar >= 0 && ubVar <= 1;
}

// FUNCTION: 0x009ECDC0
void GStrokerAA::calcInitialJoinParam(const GStrokeVertexType &v1Arg, const GStrokeVertexType &v2Arg,
                                      const WidthsType &wArg, JoinParamType &pArg)
{
    GCoordType dxVar = (v2Arg.y - v1Arg.y) / v1Arg.dist;
    GCoordType dyVar = (v1Arg.x - v2Arg.x) / v1Arg.dist;
    pArg.dx3SolidL = dxVar * wArg.solidWidthL;
    pArg.dy3SolidL = dyVar * wArg.solidWidthL;
    pArg.dx3SolidR = dxVar * wArg.solidWidthR;
    pArg.dy3SolidR = dyVar * wArg.solidWidthR;
    pArg.dx3TotalL = dxVar * wArg.totalWidthL;
    pArg.dy3TotalL = dyVar * wArg.totalWidthL;
    pArg.dx3TotalR = dxVar * wArg.totalWidthR;
    pArg.dy3TotalR = dyVar * wArg.totalWidthR;
    pArg.xMiterNextL = v1Arg.x - pArg.dx3TotalL;
    pArg.yMiterNextL = v1Arg.y - pArg.dy3TotalL;
    pArg.xMiterNextR = v1Arg.x + pArg.dx3TotalR;
    pArg.yMiterNextR = v1Arg.y + pArg.dy3TotalR;
    pArg.dMiterNextL = wArg.totalWidthL;
    pArg.dMiterNextR = wArg.totalWidthR;
    pArg.badMiterNextL = pArg.badMiterNextR = pArg.rightTurnNext = pArg.overlapThis = false;
}

// FUNCTION: 0x009ECEA0
void GStrokerAA::calcWidths(WidthsType &wArg) const
{
    wArg.solidWidthL = WidthLeft;
    wArg.solidWidthR = WidthRight;

    if (wArg.solidWidthL < 0)
        wArg.solidWidthL = 0;
    if (wArg.solidWidthR < 0)
        wArg.solidWidthR = 0;

    wArg.totalWidthL = wArg.solidWidthL + AaWidthLeft;
    wArg.totalWidthR = wArg.solidWidthR + AaWidthRight;

    wArg.solidCoeffL = (wArg.totalWidthL == 0) ? 1 : wArg.solidWidthL / wArg.totalWidthL;
    wArg.solidCoeffR = (wArg.totalWidthR == 0) ? 1 : wArg.solidWidthR / wArg.totalWidthR;

    wArg.solidLimitL = MiterLimit * wArg.solidWidthL;
    wArg.solidLimitR = MiterLimit * wArg.solidWidthR;
    wArg.totalLimitL = MiterLimit * wArg.totalWidthL;
    wArg.totalLimitR = MiterLimit * wArg.totalWidthR;

    wArg.totalWidth = (wArg.totalWidthL + wArg.totalWidthR) / 2;
    wArg.solidWidth = (wArg.solidWidthL + wArg.solidWidthR) / 2;

    wArg.solidFlagL = wArg.solidWidthL > 0;
    wArg.solidFlagR = wArg.solidWidthR > 0;
    wArg.aaFlagL = AaWidthLeft > 0;
    wArg.aaFlagR = AaWidthRight > 0;

    wArg.solidFlag = wArg.solidFlagL || wArg.solidFlagR || (StyleLeft != StyleRight);

    wArg.rightSideCalc = wArg.totalWidthR > wArg.totalWidthL;
    wArg.widthCoeff = wArg.rightSideCalc ? wArg.totalWidthL / wArg.totalWidthR : wArg.totalWidthR / wArg.totalWidthL;
}

// FUNCTION: 0x009ED010
void GStrokerAA::calcJoinParam(const GStrokeVertexType &v1Arg, const GStrokeVertexType &v2Arg,
                               const GStrokeVertexType &v3Arg, const WidthsType &wArg, JoinParamType &pArg)
{

    pArg.dx1SolidL = pArg.dx2SolidL;
    pArg.dy1SolidL = pArg.dy2SolidL;
    pArg.dx1SolidR = pArg.dx2SolidR;
    pArg.dy1SolidR = pArg.dy2SolidR;

    pArg.dx1TotalL = pArg.dx2TotalL;
    pArg.dy1TotalL = pArg.dy2TotalL;
    pArg.dx1TotalR = pArg.dx2TotalR;
    pArg.dy1TotalR = pArg.dy2TotalR;

    pArg.dx2SolidL = pArg.dx3SolidL;
    pArg.dy2SolidL = pArg.dy3SolidL;
    pArg.dx2SolidR = pArg.dx3SolidR;
    pArg.dy2SolidR = pArg.dy3SolidR;

    pArg.dx2TotalL = pArg.dx3TotalL;
    pArg.dy2TotalL = pArg.dy3TotalL;
    pArg.dx2TotalR = pArg.dx3TotalR;
    pArg.dy2TotalR = pArg.dy3TotalR;

    GCoordType dxVar = (v3Arg.y - v2Arg.y) / v2Arg.dist;
    GCoordType dyVar = (v2Arg.x - v3Arg.x) / v2Arg.dist;
    pArg.dx3SolidL = dxVar * wArg.solidWidthL;
    pArg.dy3SolidL = dyVar * wArg.solidWidthL;
    pArg.dx3SolidR = dxVar * wArg.solidWidthR;
    pArg.dy3SolidR = dyVar * wArg.solidWidthR;

    pArg.dx3TotalL = dxVar * wArg.totalWidthL;
    pArg.dy3TotalL = dyVar * wArg.totalWidthL;
    pArg.dx3TotalR = dxVar * wArg.totalWidthR;
    pArg.dy3TotalR = dyVar * wArg.totalWidthR;

    pArg.xMiterPrevL = pArg.xMiterThisL;
    pArg.yMiterPrevL = pArg.yMiterThisL;
    pArg.xMiterPrevR = pArg.xMiterThisR;
    pArg.yMiterPrevR = pArg.yMiterThisR;
    pArg.dMiterPrevL = pArg.dMiterThisL;
    pArg.dMiterPrevR = pArg.dMiterThisR;

    pArg.xMiterThisL = pArg.xMiterNextL;
    pArg.yMiterThisL = pArg.yMiterNextL;
    pArg.xMiterThisR = pArg.xMiterNextR;
    pArg.yMiterThisR = pArg.yMiterNextR;
    pArg.dMiterThisL = pArg.dMiterNextL;
    pArg.dMiterThisR = pArg.dMiterNextR;

    pArg.badMiterPrevL = pArg.badMiterThisL;
    pArg.badMiterPrevR = pArg.badMiterThisR;
    pArg.badMiterThisL = pArg.badMiterNextL;
    pArg.badMiterThisR = pArg.badMiterNextR;

    GCoordType epsilonVar = (v2Arg.dist + v3Arg.dist) * G_IntersectionEpsilonStroker;
    bool intersectionFailedVar = true;

    if (wArg.rightSideCalc)
    {

        dxVar = (pArg.dx1TotalR + pArg.dx2TotalR) / 2;
        dyVar = (pArg.dy1TotalR + pArg.dy2TotalR) / 2;
        pArg.dbTotalR = (GCoordType)sqrt(dxVar * dxVar + dyVar * dyVar);
        pArg.dbSolidR = pArg.dbTotalR * wArg.solidCoeffR;
        pArg.dbTotalL = pArg.dbTotalR * wArg.widthCoeff;
        pArg.dbSolidL = pArg.dbTotalL * wArg.solidCoeffL;

        if (GMath2D::CalcIntersection(v1Arg.x + pArg.dx2TotalR, v1Arg.y + pArg.dy2TotalR, v2Arg.x + pArg.dx2TotalR,
                                      v2Arg.y + pArg.dy2TotalR, v2Arg.x + pArg.dx3TotalR, v2Arg.y + pArg.dy3TotalR,
                                      v3Arg.x + pArg.dx3TotalR, v3Arg.y + pArg.dy3TotalR, &pArg.xMiterNextR,
                                      &pArg.yMiterNextR, epsilonVar))
        {
            pArg.dMiterNextR = GMath2D::CalcDistance(v2Arg.x, v2Arg.y, pArg.xMiterNextR, pArg.yMiterNextR);
            pArg.dMiterNextL = pArg.dMiterNextR * wArg.widthCoeff;
            pArg.xMiterNextL = v2Arg.x - (pArg.xMiterNextR - v2Arg.x) * wArg.widthCoeff;
            pArg.yMiterNextL = v2Arg.y - (pArg.yMiterNextR - v2Arg.y) * wArg.widthCoeff;
            intersectionFailedVar = pArg.badMiterNextL = pArg.badMiterNextR = false;
        }
    }
    else
    {

        dxVar = (pArg.dx1TotalL + pArg.dx2TotalL) / 2;
        dyVar = (pArg.dy1TotalL + pArg.dy2TotalL) / 2;
        pArg.dbTotalL = (GCoordType)sqrt(dxVar * dxVar + dyVar * dyVar);
        pArg.dbSolidL = pArg.dbTotalL * wArg.solidCoeffL;
        pArg.dbTotalR = pArg.dbTotalL * wArg.widthCoeff;
        pArg.dbSolidR = pArg.dbTotalR * wArg.solidCoeffR;

        if (GMath2D::CalcIntersection(v1Arg.x - pArg.dx2TotalL, v1Arg.y - pArg.dy2TotalL, v2Arg.x - pArg.dx2TotalL,
                                      v2Arg.y - pArg.dy2TotalL, v2Arg.x - pArg.dx3TotalL, v2Arg.y - pArg.dy3TotalL,
                                      v3Arg.x - pArg.dx3TotalL, v3Arg.y - pArg.dy3TotalL, &pArg.xMiterNextL,
                                      &pArg.yMiterNextL, epsilonVar))
        {
            pArg.dMiterNextL = GMath2D::CalcDistance(v2Arg.x, v2Arg.y, pArg.xMiterNextL, pArg.yMiterNextL);
            pArg.dMiterNextR = pArg.dMiterNextL * wArg.widthCoeff;
            pArg.xMiterNextR = v2Arg.x - (pArg.xMiterNextL - v2Arg.x) * wArg.widthCoeff;
            pArg.yMiterNextR = v2Arg.y - (pArg.yMiterNextL - v2Arg.y) * wArg.widthCoeff;
            intersectionFailedVar = pArg.badMiterNextL = pArg.badMiterNextR = false;
        }
    }

    pArg.rightTurnPrev = pArg.rightTurnThis;
    pArg.rightTurnThis = pArg.rightTurnNext;
    pArg.rightTurnNext = GMath2D::CrossProduct(v1Arg, v2Arg, v3Arg) > 0;

    if (intersectionFailedVar)
    {

        dxVar = wArg.rightSideCalc ? v2Arg.x + pArg.dx2TotalR : v2Arg.x - pArg.dx2TotalL;
        dyVar = wArg.rightSideCalc ? v2Arg.y + pArg.dy2TotalR : v2Arg.y - pArg.dy2TotalL;
        if ((GMath2D::CrossProduct(v1Arg.x, v1Arg.y, v2Arg.x, v2Arg.y, dxVar, dyVar) < 0) ==
            (GMath2D::CrossProduct(v2Arg.x, v2Arg.y, v3Arg.x, v3Arg.y, dxVar, dyVar) < 0))
        {
            pArg.xMiterNextL = v2Arg.x - pArg.dx2TotalL;
            pArg.yMiterNextL = v2Arg.y - pArg.dy2TotalL;
            pArg.dMiterNextL = wArg.totalLimitL;
            pArg.xMiterNextR = v2Arg.x + pArg.dx2TotalR;
            pArg.yMiterNextR = v2Arg.y + pArg.dy2TotalR;
            pArg.dMiterNextR = wArg.totalLimitR;
            pArg.badMiterNextL = pArg.badMiterNextR = false;
        }
        else
        {
            dxVar = v2Arg.x - (v1Arg.x + v3Arg.x) / 2;
            dyVar = v2Arg.y - (v1Arg.y + v3Arg.y) / 2;
            if (pArg.rightTurnNext)
            {
                pArg.xMiterNextR = v2Arg.x + pArg.dx2TotalR;
                pArg.yMiterNextR = v2Arg.y + pArg.dy2TotalR;
                pArg.dMiterNextR = wArg.totalLimitR;
                pArg.badMiterNextR = true;
                pArg.xMiterNextL = v2Arg.x + dxVar * 1024;
                pArg.yMiterNextL = v2Arg.y + dyVar * 1024;
                pArg.dMiterNextL = GMath2D::CalcDistance(v2Arg.x, v2Arg.y, pArg.xMiterNextL, pArg.yMiterNextL);
                pArg.badMiterNextL = false;
            }
            else
            {
                pArg.xMiterNextL = v2Arg.x - pArg.dx2TotalL;
                pArg.yMiterNextL = v2Arg.y - pArg.dy2TotalL;
                pArg.dMiterNextL = wArg.totalLimitL;
                pArg.badMiterNextL = true;
                pArg.xMiterNextR = v2Arg.x + dxVar * 1024;
                pArg.yMiterNextR = v2Arg.y + dyVar * 1024;
                pArg.dMiterNextR = GMath2D::CalcDistance(v2Arg.x, v2Arg.y, pArg.xMiterNextR, pArg.yMiterNextR);
                pArg.badMiterNextR = false;
            }
        }
    }

    pArg.overlapPrev = pArg.overlapThis;
    pArg.overlapThis = pArg.rightTurnThis ? pArg.badMiterThisR : pArg.badMiterThisL;

    if (!pArg.overlapThis)
    {
        pArg.overlapThis =
            MitersIntersect(pArg.xMiterThisL, pArg.yMiterThisL, pArg.xMiterThisR, pArg.yMiterThisR, pArg.xMiterNextL,
                            pArg.yMiterNextL, pArg.xMiterNextR, pArg.yMiterNextR, epsilonVar);
    }

    pArg.xSolidMiterL = v1Arg.x + (pArg.xMiterThisL - v1Arg.x) * wArg.solidCoeffL;
    pArg.ySolidMiterL = v1Arg.y + (pArg.yMiterThisL - v1Arg.y) * wArg.solidCoeffL;
    pArg.xSolidMiterR = v1Arg.x + (pArg.xMiterThisR - v1Arg.x) * wArg.solidCoeffR;
    pArg.ySolidMiterR = v1Arg.y + (pArg.yMiterThisR - v1Arg.y) * wArg.solidCoeffR;
    pArg.dSolidMiterL = pArg.dMiterThisL * wArg.solidCoeffL;
    pArg.dSolidMiterR = pArg.dMiterThisR * wArg.solidCoeffR;
}

// FUNCTION: 0x009EDA30 GPodBVector<GStrokerAA::TriangleType,6>::allocateBlock

// FUNCTION: 0x009EDAA0 GStrokerAA::addVertex

// FUNCTION: 0x009EDB10 GStrokerAA::addTriangle

// FUNCTION: 0x009EDB60
void GStrokerAA::calcButtCap(const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg, GCoordType lenArg,
                             const WidthsType &wArg, bool endFlagArg)
{
    GCoordType solidWidthLVar = endFlagArg ? wArg.solidWidthR : wArg.solidWidthL;
    GCoordType solidWidthRVar = endFlagArg ? wArg.solidWidthL : wArg.solidWidthR;
    GCoordType totalWidthLVar = endFlagArg ? wArg.totalWidthR : wArg.totalWidthL;
    GCoordType totalWidthRVar = endFlagArg ? wArg.totalWidthL : wArg.totalWidthR;

    GCoordType dxVar = (v1Arg.y - v0Arg.y) / lenArg;
    GCoordType dyVar = (v0Arg.x - v1Arg.x) / lenArg;

    GCoordType dxSolidLVar = dxVar * solidWidthLVar;
    GCoordType dySolidLVar = dyVar * solidWidthLVar;

    GCoordType dxSolidRVar = dxVar * solidWidthRVar;
    GCoordType dySolidRVar = dyVar * solidWidthRVar;

    GCoordType dxTotalLVar = dxVar * totalWidthLVar;
    GCoordType dyTotalLVar = dyVar * totalWidthLVar;

    GCoordType dxTotalRVar = dxVar * totalWidthRVar;
    GCoordType dyTotalRVar = dyVar * totalWidthRVar;

    dxVar = ((dyTotalLVar - dySolidLVar) + (dyTotalRVar - dySolidRVar)) / 2;
    dyVar = ((dxSolidLVar - dxTotalLVar) + (dxSolidRVar - dxTotalRVar)) / 2;

    unsigned buttSolidLVar = 0, buttSolidRVar = 0;
    unsigned buttTotalLVar = 0, buttTotalRVar = 0;

    bool aaFlagLVar = endFlagArg ? wArg.aaFlagR : wArg.aaFlagL;
    bool aaFlagRVar = endFlagArg ? wArg.aaFlagL : wArg.aaFlagR;

    if (wArg.aaFlagL || wArg.aaFlagR)
    {
        buttSolidLVar = addVertex(v0Arg.x - dxSolidLVar + dxVar, v0Arg.y - dySolidLVar + dyVar, -1);
        buttSolidRVar = wArg.solidFlag ? addVertex(v0Arg.x + dxSolidRVar + dxVar, v0Arg.y + dySolidRVar + dyVar, -1)
                                       : buttSolidLVar;

        buttTotalLVar =
            aaFlagLVar ? addVertex(v0Arg.x - dxTotalLVar + dxVar, v0Arg.y - dyTotalLVar + dyVar, -1) : buttSolidLVar;

        buttTotalRVar =
            aaFlagRVar ? addVertex(v0Arg.x + dxTotalRVar + dxVar, v0Arg.y + dyTotalRVar + dyVar, -1) : buttSolidRVar;
    }

    if (!endFlagArg)
    {
        SolidL = addVertex(v0Arg.x - dxSolidLVar, v0Arg.y - dySolidLVar, StyleLeft);
        TotalL = wArg.aaFlagL ? addVertex(v0Arg.x - dxTotalLVar, v0Arg.y - dyTotalLVar, -1) : SolidL;

        SolidR = wArg.solidFlag ? addVertex(v0Arg.x + dxSolidRVar, v0Arg.y + dySolidRVar, StyleRight) : SolidL;

        TotalR = wArg.aaFlagR ? addVertex(v0Arg.x + dxTotalRVar, v0Arg.y + dyTotalRVar, -1) : SolidR;
    }
    else
    {
        GAlg::SwapElements(TotalL, TotalR);
        GAlg::SwapElements(SolidL, SolidR);
    }

    if ((wArg.aaFlagL || wArg.aaFlagR) && (wArg.solidFlagL || wArg.solidFlagR))
    {
        addTriangle(buttSolidLVar, buttSolidRVar, SolidL);
        addTriangle(SolidL, buttSolidRVar, SolidR);
    }

    if (aaFlagLVar)
    {
        addTriangle(SolidL, TotalL, buttTotalLVar);
        addTriangle(SolidL, buttTotalLVar, buttSolidLVar);
    }

    if (aaFlagRVar)
    {
        addTriangle(SolidR, buttTotalRVar, TotalR);
        addTriangle(SolidR, buttSolidRVar, buttTotalRVar);
    }
}

// FUNCTION: 0x009EE090
void GStrokerAA::calcRoundCap(const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg, GCoordType lenArg,
                              const WidthsType &wArg, bool endFlagArg)
{
    GCoordType solidWidthLVar = endFlagArg ? wArg.solidWidthR : wArg.solidWidthL;
    GCoordType solidWidthRVar = endFlagArg ? wArg.solidWidthL : wArg.solidWidthR;
    GCoordType totalWidthLVar = endFlagArg ? wArg.totalWidthR : wArg.totalWidthL;
    GCoordType totalWidthRVar = endFlagArg ? wArg.totalWidthL : wArg.totalWidthR;

    GCoordType dxVar = (v1Arg.y - v0Arg.y) / lenArg;
    GCoordType dyVar = (v0Arg.x - v1Arg.x) / lenArg;

    GCoordType dxSolidLVar = dxVar * solidWidthLVar;
    GCoordType dySolidLVar = dyVar * solidWidthLVar;

    GCoordType dxSolidRVar = dxVar * solidWidthRVar;
    GCoordType dySolidRVar = dyVar * solidWidthRVar;

    GCoordType dxTotalLVar = dxVar * totalWidthLVar;
    GCoordType dyTotalLVar = dyVar * totalWidthLVar;

    GCoordType dxTotalRVar = dxVar * totalWidthRVar;
    GCoordType dyTotalRVar = dyVar * totalWidthRVar;

    GCoordType a1Var = (GCoordType)atan2(-dyTotalLVar, -dxTotalLVar);
    GCoordType a2Var = a1Var + GMath2D::Pi;
    GCoordType daVar = (GCoordType)acos(wArg.totalWidth / (wArg.totalWidth + G_StrokeCurveToleranceK * Tolerance)) * 2;
    int iVar;
    int nVar = int((a2Var - a1Var) / daVar) + 1;
    daVar = (a2Var - a1Var) / nVar;
    a1Var += daVar;

    if (endFlagArg)
    {
        SolidL = SolidR;
        TotalL = TotalR;
    }
    else
    {
        SolidL = SolidR = addVertex(v0Arg.x - dxSolidLVar, v0Arg.y - dySolidLVar, StyleLeft);
        TotalL = TotalR =
            (wArg.aaFlagL || wArg.aaFlagR) ? addVertex(v0Arg.x - dxTotalLVar, v0Arg.y - dyTotalLVar, -1) : SolidL;
    }

    GCoordType cxTotalVar = v0Arg.x + (dxTotalRVar - dxTotalLVar) / 2;
    GCoordType cyTotalVar = v0Arg.y + (dyTotalRVar - dyTotalLVar) / 2;
    GCoordType cxSolidVar = v0Arg.x + (dxSolidRVar - dxSolidLVar) / 2;
    GCoordType cySolidVar = v0Arg.y + (dySolidRVar - dySolidLVar) / 2;

    for (iVar = 0; iVar < nVar; iVar++)
    {
        dxVar = (GCoordType)cos(a1Var);
        dyVar = (GCoordType)sin(a1Var);

        GCoordType xTotalVar = cxTotalVar + dxVar * wArg.totalWidth;
        GCoordType yTotalVar = cyTotalVar + dyVar * wArg.totalWidth;
        unsigned newSolidVar, newTotalVar;

        GCoordType xSolidVar = cxSolidVar + dxVar * wArg.solidWidth;
        GCoordType ySolidVar = cySolidVar + dyVar * wArg.solidWidth;

        newSolidVar = wArg.solidFlag ? addVertex(xSolidVar, ySolidVar, endFlagArg ? StyleLeft : StyleRight) : SolidL;

        newTotalVar = (wArg.aaFlagL || wArg.aaFlagR) ? addVertex(xTotalVar, yTotalVar, -1) : newSolidVar;

        if (endFlagArg)
        {
            if (wArg.solidFlagL || wArg.solidFlagR)
            {
                addTriangle(SolidL, newSolidVar, SolidR);
            }
            if (wArg.aaFlagL || wArg.aaFlagR)
            {
                addTriangle(SolidL, TotalL, newTotalVar);
                addTriangle(SolidL, newTotalVar, newSolidVar);
            }
            SolidL = newSolidVar;
            TotalL = newTotalVar;
        }
        else
        {
            if (wArg.solidFlagL || wArg.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidVar);
            }
            if (wArg.aaFlagL || wArg.aaFlagR)
            {
                addTriangle(SolidR, TotalR, newTotalVar);
                addTriangle(SolidR, newTotalVar, newSolidVar);
            }
            SolidR = newSolidVar;
            TotalR = newTotalVar;
        }
        a1Var += daVar;
    }
}

// FUNCTION: 0x009EE6B0
void GStrokerAA::calcCap(const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg, GCoordType lenArg,
                         const WidthsType &wArg, bool endFlagArg)
{
    switch (endFlagArg ? EndLineCap : StartLineCap)
    {
    case ButtCap:
    case SquareCap:
        calcButtCap(v0Arg, v1Arg, lenArg, wArg, endFlagArg);
        break;
    case RoundCap:
        calcRoundCap(v0Arg, v1Arg, lenArg, wArg, endFlagArg);
        break;
    }
}

// FUNCTION: 0x009EE710
void GStrokerAA::calcRoundJoin(const GStrokeVertexType &v1Arg, const WidthsType &wArg, const JoinParamType &pArg)
{
    GCoordType xSolidVar, ySolidVar;
    GCoordType xTotalVar, yTotalVar;
    GCoordType dxVar, dyVar, a1Var, a2Var, daVar;
    unsigned newSolidLVar, newTotalLVar, newSolidRVar, newTotalRVar;
    int iVar, nVar;
    bool overlapVar = pArg.overlapPrev | pArg.overlapThis;

    if (pArg.rightTurnThis)
    {

        xTotalVar = overlapVar ? v1Arg.x + pArg.dx1TotalR : pArg.xMiterThisR;
        yTotalVar = overlapVar ? v1Arg.y + pArg.dy1TotalR : pArg.yMiterThisR;
        xSolidVar = v1Arg.x + (xTotalVar - v1Arg.x) * wArg.solidCoeffR;
        ySolidVar = v1Arg.y + (yTotalVar - v1Arg.y) * wArg.solidCoeffR;

        newSolidLVar = addVertex(v1Arg.x - pArg.dx1SolidL, v1Arg.y - pArg.dy1SolidL, StyleLeft);
        newTotalLVar = wArg.aaFlagL ? addVertex(v1Arg.x - pArg.dx1TotalL, v1Arg.y - pArg.dy1TotalL, -1) : newSolidLVar;

        newSolidRVar = wArg.solidFlag ? addVertex(xSolidVar, ySolidVar, StyleRight) : newSolidLVar;

        newTotalRVar = wArg.aaFlagR ? addVertex(xTotalVar, yTotalVar, -1) : newSolidRVar;

        if (wArg.solidFlagL || wArg.solidFlagR)
        {
            addTriangle(SolidL, newSolidRVar, newSolidLVar);
            addTriangle(SolidL, SolidR, newSolidRVar);
        }

        if (wArg.aaFlagL)
        {
            addTriangle(TotalL, SolidL, newSolidLVar);
            addTriangle(TotalL, newSolidLVar, newTotalLVar);
        }

        if (wArg.aaFlagR)
        {
            addTriangle(SolidR, newTotalRVar, newSolidRVar);
            addTriangle(SolidR, TotalR, newTotalRVar);
        }

        SolidL = newSolidLVar;
        TotalL = newTotalLVar;
        SolidR = newSolidRVar;
        TotalR = newTotalRVar;

        if (overlapVar)
        {
            SolidR = addVertex(v1Arg.x + pArg.dx2SolidR, v1Arg.y + pArg.dy2SolidR, StyleRight);
            TotalR = wArg.aaFlagR ? addVertex(v1Arg.x + pArg.dx2TotalR, v1Arg.y + pArg.dy2TotalR, -1) : newSolidRVar;
        }

        if (wArg.totalWidthL - pArg.dbTotalL > Tolerance * G_StrokeCurveToleranceK / 4)
        {
            a1Var = (GCoordType)atan2(-pArg.dy1TotalL, -pArg.dx1TotalL);
            a2Var = (GCoordType)atan2(-pArg.dy2TotalL, -pArg.dx2TotalL);
            if (a1Var < a2Var)
                a2Var -= 2 * GMath2D::Pi;

            daVar = (GCoordType)acos(wArg.totalWidthL / (wArg.totalWidthL + G_StrokeCurveToleranceK * Tolerance)) * 2;

            nVar = int((a1Var - a2Var) / daVar) + 1;
            daVar = (a1Var - a2Var) / nVar;
            a1Var -= daVar;

            for (iVar = 0; iVar < nVar; iVar++)
            {
                dxVar = (GCoordType)cos(a1Var);
                dyVar = (GCoordType)sin(a1Var);

                if (wArg.solidFlag)
                {
                    newSolidLVar =
                        addVertex(v1Arg.x + dxVar * wArg.solidWidthL, v1Arg.y + dyVar * wArg.solidWidthL, StyleLeft);
                }
                newTotalLVar =
                    wArg.aaFlagL ? addVertex(v1Arg.x + dxVar * wArg.totalWidthL, v1Arg.y + dyVar * wArg.totalWidthL, -1)
                                 : newSolidLVar;

                if (wArg.solidFlagL)
                {
                    addTriangle(SolidR, newSolidLVar, SolidL);
                }

                if (wArg.aaFlagL)
                {
                    addTriangle(SolidL, newSolidLVar, TotalL);
                    addTriangle(TotalL, newSolidLVar, newTotalLVar);
                }

                SolidL = newSolidLVar;
                TotalL = newTotalLVar;
                a1Var -= daVar;
            }
        }
    }
    else
    {

        xTotalVar = overlapVar ? v1Arg.x - pArg.dx1TotalL : pArg.xMiterThisL;
        yTotalVar = overlapVar ? v1Arg.y - pArg.dy1TotalL : pArg.yMiterThisL;
        xSolidVar = v1Arg.x + (xTotalVar - v1Arg.x) * wArg.solidCoeffL;
        ySolidVar = v1Arg.y + (yTotalVar - v1Arg.y) * wArg.solidCoeffL;

        newSolidRVar = addVertex(v1Arg.x + pArg.dx1SolidR, v1Arg.y + pArg.dy1SolidR, StyleRight);
        newTotalRVar = wArg.aaFlagR ? addVertex(v1Arg.x + pArg.dx1TotalR, v1Arg.y + pArg.dy1TotalR, -1) : newSolidRVar;

        newSolidLVar = wArg.solidFlag ? addVertex(xSolidVar, ySolidVar, StyleLeft) : newSolidRVar;

        newTotalLVar = wArg.aaFlagL ? addVertex(xTotalVar, yTotalVar, -1) : newSolidLVar;

        if (wArg.solidFlagL || wArg.solidFlagR)
        {
            addTriangle(SolidR, newSolidRVar, newSolidLVar);
            addTriangle(SolidR, newSolidLVar, SolidL);
        }

        if (wArg.aaFlagR)
        {
            addTriangle(TotalR, newSolidRVar, SolidR);
            addTriangle(TotalR, newTotalRVar, newSolidRVar);
        }

        if (wArg.aaFlagL)
        {
            addTriangle(SolidL, newSolidLVar, newTotalLVar);
            addTriangle(SolidL, newTotalLVar, TotalL);
        }

        SolidL = newSolidLVar;
        TotalL = newTotalLVar;
        SolidR = newSolidRVar;
        TotalR = newTotalRVar;
        if (overlapVar)
        {
            SolidL = addVertex(v1Arg.x - pArg.dx2SolidL, v1Arg.y - pArg.dy2SolidL, StyleLeft);
            TotalL = wArg.aaFlagL ? addVertex(v1Arg.x - pArg.dx2TotalL, v1Arg.y - pArg.dy2TotalL, -1) : newSolidLVar;
        }

        if (wArg.totalWidthR - pArg.dbTotalR > Tolerance * G_StrokeCurveToleranceK / 4)
        {
            a1Var = (GCoordType)atan2(pArg.dy1TotalR, pArg.dx1TotalR);
            a2Var = (GCoordType)atan2(pArg.dy2TotalR, pArg.dx2TotalR);

            if (a1Var > a2Var)
                a2Var += 2 * GMath2D::Pi;

            daVar = (GCoordType)acos(wArg.totalWidthR / (wArg.totalWidthR + G_StrokeCurveToleranceK * Tolerance)) * 2;

            nVar = int((a2Var - a1Var) / daVar) + 1;
            daVar = (a2Var - a1Var) / nVar;
            a1Var += daVar;

            for (iVar = 0; iVar < nVar; iVar++)
            {
                dxVar = (GCoordType)cos(a1Var);
                dyVar = (GCoordType)sin(a1Var);

                if (wArg.solidFlag)
                {
                    newSolidRVar =
                        addVertex(v1Arg.x + dxVar * wArg.solidWidthR, v1Arg.y + dyVar * wArg.solidWidthR, StyleRight);
                }

                newTotalRVar =
                    wArg.aaFlagR ? addVertex(v1Arg.x + dxVar * wArg.totalWidthR, v1Arg.y + dyVar * wArg.totalWidthR, -1)
                                 : newSolidRVar;

                if (wArg.solidFlagR)
                {
                    addTriangle(SolidL, SolidR, newSolidRVar);
                }

                if (wArg.aaFlagR)
                {
                    addTriangle(SolidR, TotalR, newSolidRVar);
                    addTriangle(TotalR, newTotalRVar, newSolidRVar);
                }

                SolidR = newSolidRVar;
                TotalR = newTotalRVar;
                a1Var += daVar;
            }
        }
    }
}

// FUNCTION: 0x009EF150
void GStrokerAA::calcBevelJoin(const GStrokeVertexType &v1Arg, const WidthsType &wArg, const JoinParamType &pArg,
                               LineJoinType lineJoinArg)
{
    GCoordType xSolidVar, ySolidVar, kSolidVar = 0;
    GCoordType xTotalVar, yTotalVar, kTotalVar;
    GCoordType d2Var, k2Var, x1Var, y1Var;
    unsigned newSolidLVar, newTotalLVar, newSolidRVar, newTotalRVar;
    bool overlapVar = pArg.overlapPrev | pArg.overlapThis;

    if (pArg.rightTurnThis)
    {

        xTotalVar = overlapVar ? v1Arg.x + pArg.dx1TotalR : pArg.xMiterThisR;
        yTotalVar = overlapVar ? v1Arg.y + pArg.dy1TotalR : pArg.yMiterThisR;
        xSolidVar = v1Arg.x + (xTotalVar - v1Arg.x) * wArg.solidCoeffR;
        ySolidVar = v1Arg.y + (yTotalVar - v1Arg.y) * wArg.solidCoeffR;

        if (lineJoinArg == MiterJoin)
        {

            d2Var = pArg.dSolidMiterL - pArg.dbSolidL;
            if (d2Var == 0)
                d2Var = 1;

            kSolidVar = wArg.totalLimitL - pArg.dbSolidL - wArg.totalWidthL + wArg.solidWidthL;
            if (kSolidVar > d2Var)
                kSolidVar = d2Var;

            k2Var = wArg.solidLimitL - pArg.dbSolidL;
            kSolidVar = (kSolidVar + k2Var) / (2 * d2Var);

            d2Var = pArg.dMiterThisL - pArg.dbTotalL;
            if (d2Var == 0)
                d2Var = 1;

            kTotalVar = wArg.totalLimitL - pArg.dbTotalL;

            k2Var = wArg.solidLimitL - pArg.dbTotalL + wArg.totalWidthL - wArg.solidWidthL;
            kTotalVar = (kTotalVar + k2Var) / (2 * d2Var);

            x1Var = v1Arg.x - pArg.dx1SolidL;
            y1Var = v1Arg.y - pArg.dy1SolidL;
            newSolidLVar = addVertex(x1Var + (pArg.xSolidMiterL - x1Var) * kSolidVar,
                                     y1Var + (pArg.ySolidMiterL - y1Var) * kSolidVar, StyleLeft);
        }
        else
        {
            newSolidLVar = addVertex(v1Arg.x - pArg.dx1SolidL, v1Arg.y - pArg.dy1SolidL, StyleLeft);

            d2Var = (pArg.dMiterThisL - pArg.dbTotalL);
            if (d2Var == 0)
                d2Var = 1;
            kTotalVar = (pArg.dbSolidL + wArg.totalWidthL - wArg.solidWidthL - pArg.dbTotalL) / d2Var;
        }

        if (wArg.aaFlagL)
        {
            x1Var = v1Arg.x - pArg.dx1TotalL;
            y1Var = v1Arg.y - pArg.dy1TotalL;
            newTotalLVar = addVertex(x1Var + (pArg.xMiterThisL - x1Var) * kTotalVar,
                                     y1Var + (pArg.yMiterThisL - y1Var) * kTotalVar, -1);
        }
        else
        {
            newTotalLVar = newSolidLVar;
        }

        newSolidRVar = wArg.solidFlag ? addVertex(xSolidVar, ySolidVar, StyleRight) : newSolidLVar;

        newTotalRVar = wArg.aaFlagR ? addVertex(xTotalVar, yTotalVar, -1) : newSolidRVar;

        if (wArg.solidFlagL || wArg.solidFlagR)
        {
            addTriangle(SolidL, newSolidRVar, newSolidLVar);
            addTriangle(SolidL, SolidR, newSolidRVar);
        }

        if (wArg.aaFlagL)
        {
            addTriangle(TotalL, SolidL, newSolidLVar);
            addTriangle(TotalL, newSolidLVar, newTotalLVar);
        }

        if (wArg.aaFlagR)
        {
            addTriangle(SolidR, newTotalRVar, newSolidRVar);
            addTriangle(SolidR, TotalR, newTotalRVar);
        }

        SolidL = newSolidLVar;
        TotalL = newTotalLVar;
        SolidR = newSolidRVar;
        TotalR = newTotalRVar;
        if (overlapVar)
        {
            SolidR = addVertex(v1Arg.x + pArg.dx2SolidR, v1Arg.y + pArg.dy2SolidR, StyleRight);
            TotalR = wArg.aaFlagR ? addVertex(v1Arg.x + pArg.dx2TotalR, v1Arg.y + pArg.dy2TotalR, -1) : newSolidRVar;
        }

        if (wArg.totalWidthL - pArg.dbTotalL > Tolerance * G_StrokeCurveToleranceK / 4)
        {
            if (wArg.solidFlag)
            {
                if (lineJoinArg == MiterJoin)
                {
                    x1Var = v1Arg.x - pArg.dx2SolidL;
                    y1Var = v1Arg.y - pArg.dy2SolidL;
                    newSolidLVar = addVertex(x1Var + (pArg.xSolidMiterL - x1Var) * kSolidVar,
                                             y1Var + (pArg.ySolidMiterL - y1Var) * kSolidVar, StyleLeft);
                }
                else
                {
                    newSolidLVar = addVertex(v1Arg.x - pArg.dx2SolidL, v1Arg.y - pArg.dy2SolidL, StyleLeft);
                }
            }

            if (wArg.aaFlagL)
            {
                x1Var = v1Arg.x - pArg.dx2TotalL;
                y1Var = v1Arg.y - pArg.dy2TotalL;
                newTotalLVar = addVertex(x1Var + (pArg.xMiterThisL - x1Var) * kTotalVar,
                                         y1Var + (pArg.yMiterThisL - y1Var) * kTotalVar, -1);
            }
            else
            {
                newTotalLVar = newSolidLVar;
            }

            if (wArg.solidFlagL)
            {
                addTriangle(SolidR, newSolidLVar, SolidL);
            }

            if (wArg.aaFlagL)
            {
                addTriangle(SolidL, newSolidLVar, TotalL);
                addTriangle(TotalL, newSolidLVar, newTotalLVar);
            }

            SolidL = newSolidLVar;
            TotalL = newTotalLVar;
        }
    }
    else
    {

        xTotalVar = overlapVar ? v1Arg.x - pArg.dx1TotalL : pArg.xMiterThisL;
        yTotalVar = overlapVar ? v1Arg.y - pArg.dy1TotalL : pArg.yMiterThisL;
        xSolidVar = v1Arg.x + (xTotalVar - v1Arg.x) * wArg.solidCoeffL;
        ySolidVar = v1Arg.y + (yTotalVar - v1Arg.y) * wArg.solidCoeffL;

        if (lineJoinArg == MiterJoin)
        {

            d2Var = pArg.dSolidMiterR - pArg.dbSolidR;
            if (d2Var == 0)
                d2Var = 1;
            kSolidVar = wArg.totalLimitR - pArg.dbSolidR - wArg.totalWidthR + wArg.solidWidthR;
            if (kSolidVar > d2Var)
                kSolidVar = d2Var;

            k2Var = wArg.solidLimitR - pArg.dbSolidR;
            kSolidVar = (kSolidVar + k2Var) / (2 * d2Var);

            d2Var = pArg.dMiterThisR - pArg.dbTotalR;
            if (d2Var == 0)
                d2Var = 1;

            kTotalVar = wArg.totalLimitR - pArg.dbTotalR;

            k2Var = wArg.solidLimitR - pArg.dbTotalR + wArg.totalWidthR - wArg.solidWidthR;
            kTotalVar = (kTotalVar + k2Var) / (2 * d2Var);

            x1Var = v1Arg.x + pArg.dx1SolidR;
            y1Var = v1Arg.y + pArg.dy1SolidR;
            newSolidRVar = addVertex(x1Var + (pArg.xSolidMiterR - x1Var) * kSolidVar,
                                     y1Var + (pArg.ySolidMiterR - y1Var) * kSolidVar, StyleRight);
        }
        else
        {
            newSolidRVar = addVertex(v1Arg.x + pArg.dx1SolidR, v1Arg.y + pArg.dy1SolidR, StyleRight);

            d2Var = (pArg.dMiterThisR - pArg.dbTotalR);
            if (d2Var == 0)
                d2Var = 1;
            kTotalVar = (pArg.dbSolidR + wArg.totalWidthR - wArg.solidWidthR - pArg.dbTotalR) / d2Var;
        }

        if (wArg.aaFlagR)
        {
            x1Var = v1Arg.x + pArg.dx1TotalR;
            y1Var = v1Arg.y + pArg.dy1TotalR;
            newTotalRVar = addVertex(x1Var + (pArg.xMiterThisR - x1Var) * kTotalVar,
                                     y1Var + (pArg.yMiterThisR - y1Var) * kTotalVar, -1);
        }
        else
        {
            newTotalRVar = newSolidRVar;
        }

        newSolidLVar = wArg.solidFlag ? addVertex(xSolidVar, ySolidVar, StyleLeft) : newSolidRVar;

        newTotalLVar = wArg.aaFlagL ? addVertex(xTotalVar, yTotalVar, -1) : newSolidLVar;

        if (wArg.solidFlagL || wArg.solidFlagR)
        {
            addTriangle(SolidR, newSolidRVar, newSolidLVar);
            addTriangle(SolidR, newSolidLVar, SolidL);
        }

        if (wArg.aaFlagR)
        {
            addTriangle(TotalR, newSolidRVar, SolidR);
            addTriangle(TotalR, newTotalRVar, newSolidRVar);
        }

        if (wArg.aaFlagL)
        {
            addTriangle(SolidL, newSolidLVar, newTotalLVar);
            addTriangle(SolidL, newTotalLVar, TotalL);
        }

        SolidL = newSolidLVar;
        TotalL = newTotalLVar;
        SolidR = newSolidRVar;
        TotalR = newTotalRVar;
        if (overlapVar)
        {
            SolidL = addVertex(v1Arg.x - pArg.dx2SolidL, v1Arg.y - pArg.dy2SolidL, StyleLeft);
            TotalL = wArg.aaFlagL ? addVertex(v1Arg.x - pArg.dx2TotalL, v1Arg.y - pArg.dy2TotalL, -1) : newSolidLVar;
        }

        if (wArg.totalWidthR - pArg.dbTotalR > Tolerance * G_StrokeCurveToleranceK / 4)
        {
            if (wArg.solidFlag)
            {
                if (lineJoinArg == MiterJoin)
                {
                    x1Var = v1Arg.x + pArg.dx2SolidR;
                    y1Var = v1Arg.y + pArg.dy2SolidR;
                    newSolidRVar = addVertex(x1Var + (pArg.xSolidMiterR - x1Var) * kSolidVar,
                                             y1Var + (pArg.ySolidMiterR - y1Var) * kSolidVar, StyleRight);
                }
                else
                {
                    newSolidRVar = addVertex(v1Arg.x + pArg.dx2SolidR, v1Arg.y + pArg.dy2SolidR, StyleRight);
                }
            }

            if (wArg.aaFlagR)
            {
                x1Var = v1Arg.x + pArg.dx2TotalR;
                y1Var = v1Arg.y + pArg.dy2TotalR;
                newTotalRVar = addVertex(x1Var + (pArg.xMiterThisR - x1Var) * kTotalVar,
                                         y1Var + (pArg.yMiterThisR - y1Var) * kTotalVar, -1);
            }
            else
            {
                newTotalRVar = newSolidRVar;
            }

            if (wArg.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidRVar);
            }

            if (wArg.aaFlagR)
            {
                addTriangle(SolidR, TotalR, newSolidRVar);
                addTriangle(TotalR, newTotalRVar, newSolidRVar);
            }

            SolidR = newSolidRVar;
            TotalR = newTotalRVar;
        }
    }
}

// FUNCTION: 0x009EFCA0
void GStrokerAA::calcButtJoin(const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg, GCoordType lenArg,
                              const WidthsType &wArg)
{
    GCoordType dxVar = (v1Arg.y - v0Arg.y) / lenArg;
    GCoordType dyVar = (v0Arg.x - v1Arg.x) / lenArg;

    JoinParamType pVar;
    pVar.dx1SolidL = dxVar * wArg.solidWidthL;
    pVar.dy1SolidL = dyVar * wArg.solidWidthL;
    pVar.dx1SolidR = dxVar * wArg.solidWidthR;
    pVar.dy1SolidR = dyVar * wArg.solidWidthR;
    pVar.dx1TotalL = dxVar * wArg.totalWidthL;
    pVar.dy1TotalL = dyVar * wArg.totalWidthL;
    pVar.dx1TotalR = dxVar * wArg.totalWidthR;
    pVar.dy1TotalR = dyVar * wArg.totalWidthR;

    unsigned newSolidLVar, newTotalLVar, newSolidRVar, newTotalRVar;

    newSolidLVar = addVertex(v1Arg.x - pVar.dx1SolidL, v1Arg.y - pVar.dy1SolidL, StyleLeft);
    newTotalLVar = wArg.aaFlagL ? addVertex(v1Arg.x - pVar.dx1TotalL, v1Arg.y - pVar.dy1TotalL, -1) : newSolidLVar;

    newSolidRVar =
        wArg.solidFlag ? addVertex(v1Arg.x + pVar.dx1SolidR, v1Arg.y + pVar.dy1SolidR, StyleRight) : newSolidLVar;

    newTotalRVar = wArg.aaFlagR ? addVertex(v1Arg.x + pVar.dx1TotalR, v1Arg.y + pVar.dy1TotalR, -1) : newSolidRVar;

    if (wArg.solidFlagL || wArg.solidFlagR)
    {
        addTriangle(SolidL, newSolidRVar, newSolidLVar);
        addTriangle(SolidL, SolidR, newSolidRVar);
    }

    if (wArg.aaFlagL)
    {
        addTriangle(TotalL, SolidL, newSolidLVar);
        addTriangle(TotalL, newSolidLVar, newTotalLVar);
    }

    if (wArg.aaFlagR)
    {
        addTriangle(SolidR, newTotalRVar, newSolidRVar);
        addTriangle(SolidR, TotalR, newTotalRVar);
    }

    SolidL = newSolidLVar;
    TotalL = newTotalLVar;
    SolidR = newSolidRVar;
    TotalR = newTotalRVar;
}

// FUNCTION: 0x009F0020
void GStrokerAA::calcMiterJoin(const GStrokeVertexType &v1Arg, const WidthsType &wArg, JoinParamType &pArg,
                               LineJoinType lineJoinArg)
{
    GCoordType xSolidLVar, ySolidLVar, xSolidRVar, ySolidRVar;
    GCoordType xTotalLVar, yTotalLVar, xTotalRVar, yTotalRVar;
    unsigned newSolidLVar, newTotalLVar, newSolidRVar, newTotalRVar;
    bool overlapVar = pArg.overlapPrev | pArg.overlapThis;

    if (pArg.rightTurnThis)
    {

        xTotalLVar = pArg.xMiterThisL;
        yTotalLVar = pArg.yMiterThisL;
        xSolidLVar = v1Arg.x + (xTotalLVar - v1Arg.x) * wArg.solidCoeffL;
        ySolidLVar = v1Arg.y + (yTotalLVar - v1Arg.y) * wArg.solidCoeffL;
        if (pArg.dMiterThisL > wArg.totalLimitL)
        {

            switch (lineJoinArg)
            {
            case MiterJoin:
            case MiterBevelJoin:
                calcBevelJoin(v1Arg, wArg, pArg, lineJoinArg);
                return;
            case MiterRoundJoin:
                calcRoundJoin(v1Arg, wArg, pArg);
                return;
            default:
                break;
            }
        }

        xTotalRVar = overlapVar ? v1Arg.x + pArg.dx1TotalR : pArg.xMiterThisR;
        yTotalRVar = overlapVar ? v1Arg.y + pArg.dy1TotalR : pArg.yMiterThisR;
        xSolidRVar = v1Arg.x + (xTotalRVar - v1Arg.x) * wArg.solidCoeffR;
        ySolidRVar = v1Arg.y + (yTotalRVar - v1Arg.y) * wArg.solidCoeffR;
    }
    else
    {

        xTotalRVar = pArg.xMiterThisR;
        yTotalRVar = pArg.yMiterThisR;
        xSolidRVar = v1Arg.x + (xTotalRVar - v1Arg.x) * wArg.solidCoeffR;
        ySolidRVar = v1Arg.y + (yTotalRVar - v1Arg.y) * wArg.solidCoeffR;
        if (pArg.dMiterThisR > wArg.totalLimitR)
        {

            switch (lineJoinArg)
            {
            case MiterJoin:
            case MiterBevelJoin:
                calcBevelJoin(v1Arg, wArg, pArg, lineJoinArg);
                return;
            case MiterRoundJoin:
                calcRoundJoin(v1Arg, wArg, pArg);
                return;
            default:
                break;
            }
        }

        xTotalLVar = overlapVar ? v1Arg.x - pArg.dx1TotalL : pArg.xMiterThisL;
        yTotalLVar = overlapVar ? v1Arg.y - pArg.dy1TotalL : pArg.yMiterThisL;
        xSolidLVar = v1Arg.x + (xTotalLVar - v1Arg.x) * wArg.solidCoeffL;
        ySolidLVar = v1Arg.y + (yTotalLVar - v1Arg.y) * wArg.solidCoeffL;
    }

    newSolidLVar = addVertex(xSolidLVar, ySolidLVar, StyleLeft);
    newTotalLVar = wArg.aaFlagL ? addVertex(xTotalLVar, yTotalLVar, -1) : newSolidLVar;

    newSolidRVar = wArg.solidFlag ? addVertex(xSolidRVar, ySolidRVar, StyleRight) : newSolidLVar;

    newTotalRVar = wArg.aaFlagR ? addVertex(xTotalRVar, yTotalRVar, -1) : newSolidRVar;

    if (wArg.solidFlagL || wArg.solidFlagR)
    {
        addTriangle(SolidL, newSolidRVar, newSolidLVar);
        addTriangle(SolidL, SolidR, newSolidRVar);
    }

    if (wArg.aaFlagL)
    {
        addTriangle(TotalL, SolidL, newSolidLVar);
        addTriangle(TotalL, newSolidLVar, newTotalLVar);
    }

    if (wArg.aaFlagR)
    {
        addTriangle(SolidR, newTotalRVar, newSolidRVar);
        addTriangle(SolidR, TotalR, newTotalRVar);
    }

    SolidL = newSolidLVar;
    TotalL = newTotalLVar;
    SolidR = newSolidRVar;
    TotalR = newTotalRVar;

    if (overlapVar)
    {
        if (pArg.rightTurnThis)
        {
            SolidR = addVertex(v1Arg.x + pArg.dx2SolidR, v1Arg.y + pArg.dy2SolidR, StyleRight);
            TotalR = wArg.aaFlagR ? addVertex(v1Arg.x + pArg.dx2TotalR, v1Arg.y + pArg.dy2TotalR, -1) : newSolidRVar;
        }
        else
        {
            SolidL = addVertex(v1Arg.x - pArg.dx2SolidL, v1Arg.y - pArg.dy2SolidL, StyleLeft);
            TotalL = wArg.aaFlagL ? addVertex(v1Arg.x - pArg.dx2TotalL, v1Arg.y - pArg.dy2TotalL, -1) : newSolidLVar;
        }
    }
}

// FUNCTION: 0x009F04F0
void GStrokerAA::calcJoin(const GStrokeVertexType &v1Arg, const GStrokeVertexType &v2Arg,
                          const GStrokeVertexType &v3Arg, const WidthsType &wArg, JoinParamType &pArg)
{
    calcJoinParam(v1Arg, v2Arg, v3Arg, wArg, pArg);
    switch (LineJoin)
    {
    case MiterJoin:
    case MiterBevelJoin:
    case MiterRoundJoin:
        calcMiterJoin(v1Arg, wArg, pArg, LineJoin);
        break;

    case RoundJoin:
        calcRoundJoin(v1Arg, wArg, pArg);
        break;

    case BevelJoin:
        calcBevelJoin(v1Arg, wArg, pArg, BevelJoin);
        break;
    }
}

// FUNCTION: 0x009F0570
void GStrokerAA::tessellate()
{
    SolidL = unsigned(MarkerSolidL);
    SolidR = unsigned(MarkerSolidR);
    TotalL = unsigned(MarkerTotalL);
    TotalR = unsigned(MarkerTotalR);

    WidthsType widthsVar;
    calcWidths(widthsVar);

    JoinParamType joinParamVar;

    unsigned iVar;
    if (Path.IsClosed())
    {
        if (Path.GetNumVertices() < 3)
            return;

        calcJoinParam(Path.GetVertex(Path.GetNumVertices() - 2), Path.GetVertex(Path.GetNumVertices() - 1),
                      Path.GetVertex(0), widthsVar, joinParamVar);

        calcJoinParam(Path.GetVertex(Path.GetNumVertices() - 1), Path.GetVertex(0), Path.GetVertex(1), widthsVar,
                      joinParamVar);

        unsigned startTriVar = Triangles.size();
        for (iVar = 0; iVar < Path.GetNumVertices(); iVar++)
        {
            calcJoin(Path.GetVertex(iVar), Path.GetVertexNext(iVar), Path.GetVertexForw(iVar), widthsVar, joinParamVar);
        }
        for (iVar = 0; iVar < 6 && startTriVar + iVar < Triangles.size(); iVar++)
        {
            TriangleType &triVar = Triangles[startTriVar + iVar];
            if (triVar.v1 == MarkerSolidL)
                triVar.v1 = SolidL;
            if (triVar.v1 == MarkerSolidR)
                triVar.v1 = SolidR;
            if (triVar.v1 == MarkerTotalL)
                triVar.v1 = TotalL;
            if (triVar.v1 == MarkerTotalR)
                triVar.v1 = TotalR;
            if (triVar.v2 == MarkerSolidL)
                triVar.v2 = SolidL;
            if (triVar.v2 == MarkerSolidR)
                triVar.v2 = SolidR;
            if (triVar.v2 == MarkerTotalL)
                triVar.v2 = TotalL;
            if (triVar.v2 == MarkerTotalR)
                triVar.v2 = TotalR;
            if (triVar.v3 == MarkerSolidL)
                triVar.v3 = SolidL;
            if (triVar.v3 == MarkerSolidR)
                triVar.v3 = SolidR;
            if (triVar.v3 == MarkerTotalL)
                triVar.v3 = TotalL;
            if (triVar.v3 == MarkerTotalR)
                triVar.v3 = TotalR;
        }
    }
    else
    {
        if (Path.GetNumVertices() < 2)
            return;

        GCoordType avrIncVar = (WidthLeft + WidthRight) / 2;
        if (StartLineCap == SquareCap)
        {
            GStrokeVertexType &v0Var = Path.GetVertex(0);
            GStrokeVertexType &v1Var = Path.GetVertex(1);
            v0Var.x -= (v1Var.x - v0Var.x) * avrIncVar / v0Var.dist;
            v0Var.y -= (v1Var.y - v0Var.y) * avrIncVar / v0Var.dist;
            v0Var.dist += avrIncVar;
        }

        if (EndLineCap == SquareCap)
        {
            GStrokeVertexType &v0Var = Path.GetVertex(Path.GetNumVertices() - 2);
            GStrokeVertexType &v1Var = Path.GetVertex(Path.GetNumVertices() - 1);
            v1Var.x += (v1Var.x - v0Var.x) * avrIncVar / v0Var.dist;
            v1Var.y += (v1Var.y - v0Var.y) * avrIncVar / v0Var.dist;
            v0Var.dist += avrIncVar;
        }

        calcCap(Path.GetVertex(0), Path.GetVertex(1), Path.GetVertex(0).dist, widthsVar, false);

        if (Path.GetNumVertices() > 2)
        {
            calcInitialJoinParam(Path.GetVertex(0), Path.GetVertex(1), widthsVar, joinParamVar);

            calcJoinParam(Path.GetVertex(0), Path.GetVertex(1), Path.GetVertex(2), widthsVar, joinParamVar);

            unsigned endVar = Path.GetNumVertices() - 2;
            for (iVar = 1; iVar < endVar; iVar++)
            {
                calcJoin(Path.GetVertex(iVar), Path.GetVertex(iVar + 1), Path.GetVertex(iVar + 2), widthsVar,
                         joinParamVar);
            }

            const GStrokeVertexType &v0Var = Path.GetVertex(endVar);
            const GStrokeVertexType &v1Var = Path.GetVertex(endVar + 1);
            GStrokeVertexType vLastVar;
            vLastVar.x = 2 * v1Var.x - v0Var.x;
            vLastVar.y = 2 * v1Var.y - v0Var.y;
            vLastVar.dist = v0Var.dist;
            calcJoin(Path.GetVertex(iVar), Path.GetVertex(iVar + 1), vLastVar, widthsVar, joinParamVar);
        }

        calcButtJoin(Path.GetVertex(Path.GetNumVertices() - 2), Path.GetVertex(Path.GetNumVertices() - 1),
                     Path.GetVertex(Path.GetNumVertices() - 2).dist, widthsVar);

        calcCap(Path.GetVertex(Path.GetNumVertices() - 1), Path.GetVertex(Path.GetNumVertices() - 2),
                Path.GetVertex(Path.GetNumVertices() - 2).dist, widthsVar, true);
    }
}

// FUNCTION: 0x009F0C00
void GStrokerAA::Tessellate(const GCompoundShape &srcShapeArg, int srcStyleArg)
{
    RemoveAll();
    unsigned iVar, jVar;
    for (iVar = 0; iVar < srcShapeArg.GetNumPaths(); iVar++)
    {
        const GCompoundShape::SPath &srcPathVar = srcShapeArg.GetPath(iVar);
        if ((srcStyleArg < 0 || srcPathVar.GetLineStyle() == srcStyleArg) && srcPathVar.GetNumVertices())
        {
            bool mergeVar = false;
            if (Path.GetNumVertices())
            {
                const GStrokeVertexType &v0Var = Path.GetVertex(Path.GetNumVertices() - 1);
                const GPointType v1Var = srcPathVar.GetVertex(0);
                if (GMath2D::CalcDistance(v0Var, v1Var) <= G_StrokeVertexDistEpsilon)
                {
                    mergeVar = true;
                }
            }
            if (mergeVar)
            {
                for (jVar = 1; jVar < srcPathVar.GetNumVertices(); jVar++)
                {
                    const GPointType &vVar = srcPathVar.GetVertex(jVar);
                    Path.AddVertex(GStrokeVertexType(vVar.x, vVar.y));
                }
            }
            else
            {
                if (Path.GetNumVertices())
                {
                    Path.ClosePath(false);
                    tessellate();
                    Path.RemoveAll();
                }
                for (jVar = 0; jVar < srcPathVar.GetNumVertices(); jVar++)
                {
                    const GPointType &vVar = srcPathVar.GetVertex(jVar);
                    Path.AddVertex(GStrokeVertexType(vVar.x, vVar.y));
                }
            }
        }
    }
    if (Path.GetNumVertices() > 1)
    {
        Path.ClosePath(false);
        tessellate();
    }
}
