// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRasterizer.h"

// FUNCTION: 0x009E1B70
GRasterizer::GRasterizer() :
FillRule(FillNonZero),
Gamma(1.0f),
Cells(),
SortedCells(),
SortedYs(),
CurrCell(),
MinX(0x7FFFFFFF),
MinY(0x7FFFFFFF),
MaxX(-0x7FFFFFFF),
MaxY(-0x7FFFFFFF),
StartX(0),
StartY(0),
LastX(0),
LastY(0)
{
    CurrCell.x = 0x7FFFFFFF;
    CurrCell.y = 0x7FFFFFFF;
    CurrCell.Cover = 0;
    CurrCell.Area = 0;
}

// FUNCTION: 0x009E16E0
void GRasterizer::Reset()
{
    Cells.removeAll();
    SortedCells.removeAll();
    SortedYs.removeAll();
    CurrCell.x = 0x7FFFFFFF;
    CurrCell.y = 0x7FFFFFFF;
    CurrCell.Cover = 0;
    CurrCell.Area = 0;
    MinX = 0x7FFFFFFF;
    MinY = 0x7FFFFFFF;
    MaxX = -0x7FFFFFFF;
    MaxY = -0x7FFFFFFF;
    StartX = 0;
    StartY = 0;
    LastX = 0;
    LastY = 0;
}

// FUNCTION: 0x009E1C30
void GRasterizer::SetGamma(GCoordType gArg)
{
    if(gArg == 1)
    {
        GammaLut.removeAll();
    }
    else
    {
        int iVar;
        GammaLut.allocate(AntiAliasScale);
        for(iVar = 0; iVar < AntiAliasScale; iVar++)
        {
            GammaLut[iVar] =
            unsigned(pow(GCoordType(iVar) / AntiAliasMask, gArg) *
            AntiAliasMask + GCoordType(0.5));
        }

    }
    Gamma = gArg;
}

// FUNCTION: 0x009E16B0
void GRasterizer::MoveTo(GCoordType xArg, GCoordType yArg)
{
    StartX = LastX = int(xArg * SubpixelScale);
    StartY = LastY = int(yArg * SubpixelScale);
}

// FUNCTION: 0x009E2440
void GRasterizer::LineTo(GCoordType xArg, GCoordType yArg)
{
    int xiVar = int(xArg * SubpixelScale);
    int yiVar = int(yArg * SubpixelScale);
    line(LastX, LastY, xiVar, yiVar);
    LastX = xiVar;
    LastY = yiVar;
}

// FUNCTION: 0x009E2490
void GRasterizer::ClosePolygon()
{
    line(LastX, LastY, StartX, StartY);
    LastX = StartX;
    LastY = StartY;
}

// FUNCTION: 0x009E24C0
void GRasterizer::AddShapeScaled(const GCompoundShape& shapeArg,
GCoordType scaleXArg, GCoordType scaleYArg,
GCoordType transXArg, GCoordType transYArg,
int activeStyleArg)
{
    unsigned iVar, jVar;
    for(iVar = 0; iVar < shapeArg.GetNumPaths(); iVar++)
    {
        const GCompoundShape::SPath& athVar = shapeArg.GetPath(iVar);
        if(athVar.GetLeftStyle() != athVar.GetRightStyle())
        {
            if((activeStyleArg >= 0 &&
            athVar.GetLeftStyle() == activeStyleArg) ||
            (activeStyleArg < 0 &&
            athVar.GetLeftStyle() >= 0))
            {
                MoveTo(athVar.GetVertex(0).x * scaleXArg + transXArg,
                athVar.GetVertex(0).y * scaleYArg + transYArg);
                for(jVar = 1; jVar < athVar.GetNumVertices(); jVar++)
                {
                    LineTo(athVar.GetVertex(jVar).x * scaleXArg + transXArg,
                    athVar.GetVertex(jVar).y * scaleYArg + transYArg);
                }
            }

            if((activeStyleArg >= 0 &&
            athVar.GetRightStyle() == activeStyleArg) ||
            (activeStyleArg < 0 &&
            athVar.GetRightStyle() >= 0))
            {
                MoveTo(athVar.GetVertex(athVar.GetNumVertices() - 1).x * scaleXArg + transXArg,
                athVar.GetVertex(athVar.GetNumVertices() - 1).y * scaleYArg + transYArg);
                for(jVar = athVar.GetNumVertices(); jVar > 1; jVar--)
                {
                    LineTo(athVar.GetVertex(jVar-2).x * scaleXArg + transXArg,
                    athVar.GetVertex(jVar-2).y * scaleYArg + transYArg);
                }
            }
        }
    }
}

// FUNCTION: 0x009E2710
void GRasterizer::AddShape(const GCompoundShape& shapeArg,
GCoordType ratioArg,
int activeStyleArg)
{
    AddShapeScaled(shapeArg, ratioArg, ratioArg, 0, 0, activeStyleArg);
}

// FUNCTION: 0x009E1D40
void GRasterizer::horLine(int eyArg, int x1Arg, int y1Arg, int x2Arg, int y2Arg)
{
    int ex1Var = x1Arg >> SubpixelShift;
    int ex2Var = x2Arg >> SubpixelShift;
    int fx1Var = x1Arg & SubpixelMask;
    int fx2Var = x2Arg & SubpixelMask;

    int deltaVar, pVar, firstVar, dxVar;
    int incrVar, liftVar, modVar, remVar;

    if(y1Arg == y2Arg)
    {
        setCurrCell(ex2Var, eyArg);
        return;
    }

    if(ex1Var == ex2Var)
    {
        deltaVar = y2Arg - y1Arg;
        CurrCell.Cover += deltaVar;
        CurrCell.Area += (fx1Var + fx2Var) * deltaVar;
        return;
    }

    pVar = (SubpixelScale - fx1Var) * (y2Arg - y1Arg);
    firstVar = SubpixelScale;
    incrVar = 1;

    dxVar = x2Arg - x1Arg;

    if(dxVar < 0)
    {
        pVar = fx1Var * (y2Arg - y1Arg);
        firstVar = 0;
        incrVar = -1;
        dxVar = -dxVar;
    }

    deltaVar = pVar / dxVar;
    modVar = pVar % dxVar;

    if(modVar < 0)
    {
        deltaVar--;
        modVar += dxVar;
    }

    CurrCell.Cover += deltaVar;
    CurrCell.Area += (fx1Var + firstVar) * deltaVar;

    ex1Var += incrVar;
    setCurrCell(ex1Var, eyArg);
    y1Arg += deltaVar;

    if(ex1Var != ex2Var)
    {
        pVar = SubpixelScale * (y2Arg - y1Arg + deltaVar);
        liftVar = pVar / dxVar;
        remVar = pVar % dxVar;

        if (remVar < 0)
        {
            liftVar--;
            remVar += dxVar;
        }

        modVar -= dxVar;

        while(ex1Var != ex2Var)
        {
            deltaVar = liftVar;
            modVar += remVar;
            if(modVar >= 0)
            {
                modVar -= dxVar;
                deltaVar++;
            }

            CurrCell.Cover += deltaVar;
            CurrCell.Area += SubpixelScale * deltaVar;

            y1Arg += deltaVar;
            ex1Var += incrVar;
            setCurrCell(ex1Var, eyArg);
        }
    }
    deltaVar = y2Arg - y1Arg;
    CurrCell.Cover += deltaVar;
    CurrCell.Area += (fx2Var + SubpixelScale - firstVar) * deltaVar;
}

// FUNCTION: 0x009E1F50
void GRasterizer::line(int x1Arg, int y1Arg, int x2Arg, int y2Arg)
{
    int dxVar = x2Arg - x1Arg;
    int dyVar = y2Arg - y1Arg;
    int ex1Var = x1Arg >> SubpixelShift;
    int ey1Var = y1Arg >> SubpixelShift;
    int ex2Var = x2Arg >> SubpixelShift;
    int ey2Var = y2Arg >> SubpixelShift;
    int fy1Var = y1Arg & SubpixelMask;
    int fy2Var = y2Arg & SubpixelMask;

    int xFromVar, xToVar;
    int pVar, remVar, modVar, liftVar, deltaVar, firstVar, incrVar;

    if(ex1Var < MinX) MinX = ex1Var;
    if(ex1Var > MaxX) MaxX = ex1Var;
    if(ey1Var < MinY) MinY = ey1Var;
    if(ey1Var > MaxY) MaxY = ey1Var;
    if(ex2Var < MinX) MinX = ex2Var;
    if(ex2Var > MaxX) MaxX = ex2Var;
    if(ey2Var < MinY) MinY = ey2Var;
    if(ey2Var > MaxY) MaxY = ey2Var;

    setCurrCell(ex1Var, ey1Var);

    if(ey1Var == ey2Var)
    {
        horLine(ey1Var, x1Arg, fy1Var, x2Arg, fy2Var);
        return;
    }

    incrVar = 1;
    if(dxVar == 0)
    {
        int exVar = x1Arg >> SubpixelShift;
        int twoFxVar = (x1Arg - (exVar << SubpixelShift)) << 1;
        int areaVar;

        firstVar = SubpixelScale;
        if(dyVar < 0)
        {
            firstVar = 0;
            incrVar = -1;
        }

        deltaVar = firstVar - fy1Var;
        CurrCell.Cover += deltaVar;
        CurrCell.Area += twoFxVar * deltaVar;

        ey1Var += incrVar;
        setCurrCell(exVar, ey1Var);

        deltaVar = firstVar + firstVar - SubpixelScale;
        areaVar = twoFxVar * deltaVar;
        while(ey1Var != ey2Var)
        {
            CurrCell.Cover = deltaVar;
            CurrCell.Area = areaVar;
            ey1Var += incrVar;
            setCurrCell(exVar, ey1Var);
        }

        deltaVar = fy2Var - SubpixelScale + firstVar;
        CurrCell.Cover += deltaVar;
        CurrCell.Area += twoFxVar * deltaVar;
        return;
    }

    pVar = (SubpixelScale - fy1Var) * dxVar;
    firstVar = SubpixelScale;

    if(dyVar < 0)
    {
        pVar = fy1Var * dxVar;
        firstVar = 0;
        incrVar = -1;
        dyVar = -dyVar;
    }

    deltaVar = pVar / dyVar;
    modVar = pVar % dyVar;

    if(modVar < 0)
    {
        deltaVar--;
        modVar += dyVar;
    }

    xFromVar = x1Arg + deltaVar;
    horLine(ey1Var, x1Arg, fy1Var, xFromVar, firstVar);

    ey1Var += incrVar;
    setCurrCell(xFromVar >> SubpixelShift, ey1Var);

    if(ey1Var != ey2Var)
    {
        pVar = SubpixelScale * dxVar;
        liftVar = pVar / dyVar;
        remVar = pVar % dyVar;

        if(remVar < 0)
        {
            liftVar--;
            remVar += dyVar;
        }
        modVar -= dyVar;

        while(ey1Var != ey2Var)
        {
            deltaVar = liftVar;
            modVar += remVar;
            if (modVar >= 0)
            {
                modVar -= dyVar;
                deltaVar++;
            }

            xToVar = xFromVar + deltaVar;
            horLine(ey1Var, xFromVar, SubpixelScale - firstVar, xToVar, firstVar);
            xFromVar = xToVar;

            ey1Var += incrVar;
            setCurrCell(xFromVar >> SubpixelShift, ey1Var);
        }
    }
    horLine(ey1Var, xFromVar, SubpixelScale - firstVar, x2Arg, fy2Var);
}

// FUNCTION: 0x009E22D0
bool GRasterizer::SortCells()
{
    if(CurrCell.Area | CurrCell.Cover)
    {
        Cells.add(CurrCell);
    }
    CurrCell.x = 0x7FFFFFFF;
    CurrCell.y = 0x7FFFFFFF;
    CurrCell.Cover = 0;
    CurrCell.Area = 0;

    if(Cells.size() == 0)
    return false;
    if(SortedYs.size())
    return true;

    SortedCells.allocate(Cells.size(), 256);

    SortedYs.allocate(MaxY - MinY + 1, 16);
    SortedYs.zero();

    unsigned iVar;

    for(iVar = 0; iVar < Cells.size(); iVar++)
    {
        SortedYs[Cells[iVar].y - MinY].Start++;
    }

    unsigned startVar = 0;
    for(iVar = 0; iVar < SortedYs.size(); iVar++)
    {
        unsigned vVar = SortedYs[iVar].Start;
        SortedYs[iVar].Start = startVar;
        startVar += vVar;
    }

    for(iVar = 0; iVar < Cells.size(); iVar++)
    {
        Cell* cellVar = &Cells[iVar];
        SortedY& currYVar = SortedYs[cellVar->y - MinY];
        SortedCells[currYVar.Start + currYVar.Count] = cellVar;
        ++currYVar.Count;
    }

    for(iVar = 0; iVar < SortedYs.size(); iVar++)
    {
        const SortedY& currYVar = SortedYs[iVar];
        if(currYVar.Count)
        {
            GArrayAdaptor<Cell*> sortedCellsVar(
            SortedCells.data() + currYVar.Start,
            currYVar.Count);

            GAlg::QuickSort(sortedCellsVar, cellXLess);
        }
    }
    return true;
}

// FUNCTION: 0x009E1720
void GRasterizer::SweepScanline(unsigned scanlineArg, unsigned char* pRasterArg,
unsigned numChannelsArg) const
{
    if(scanlineArg >= SortedYs.size()) return;

    unsigned numCellsVar = SortedYs[scanlineArg].Count;
    const Cell* const* cellsVar = &SortedCells[SortedYs[scanlineArg].Start];
    int coverVar = 0;

    while(numCellsVar)
    {
        const Cell* currCellVar = *cellsVar;
        int xVar = currCellVar->x;
        int areaVar = currCellVar->Area;
        unsigned alphaVar;

        coverVar += currCellVar->Cover;

        while(--numCellsVar)
        {
            currCellVar = *++cellsVar;
            if(currCellVar->x != xVar)
            break;
            areaVar += currCellVar->Area;
            coverVar += currCellVar->Cover;
        }

        if(areaVar)
        {
            alphaVar = calcAlpha((coverVar << (SubpixelShift + 1)) - areaVar);
            UByte* pVar = pRasterArg + (xVar - MinX) * numChannelsArg;
            for (unsigned jVar = 0; jVar < numChannelsArg; jVar++)
            *pVar++ = UByte(alphaVar);
            xVar++;
        }

        if(numCellsVar && currCellVar->x > xVar)
        {
            alphaVar = calcAlpha(coverVar << (SubpixelShift + 1));
            if (alphaVar)
            {
                memset(pRasterArg + (xVar - MinX) * numChannelsArg,
                alphaVar,
                (currCellVar->x - xVar) * numChannelsArg);
            }
        }
    }
}

void GRasterizer::SweepScanlineThreshold(unsigned scanlineArg, unsigned char* pRasterArg,
unsigned numChannelsArg, unsigned thresholdArg) const
{
    if(scanlineArg >= SortedYs.size()) return;

    unsigned numCellsVar = SortedYs[scanlineArg].Count;
    const Cell* const* cellsVar = &SortedCells[SortedYs[scanlineArg].Start];
    int coverVar = 0;

    while(numCellsVar)
    {
        const Cell* currCellVar = *cellsVar;
        int xVar = currCellVar->x;
        int areaVar = currCellVar->Area;
        unsigned alphaVar;

        coverVar += currCellVar->Cover;

        while(--numCellsVar)
        {
            currCellVar = *++cellsVar;
            if(currCellVar->x != xVar)
            break;
            areaVar += currCellVar->Area;
            coverVar += currCellVar->Cover;
        }

        if(areaVar)
        {
            alphaVar = calcAlpha((coverVar << (SubpixelShift + 1)) - areaVar, thresholdArg);
            if(alphaVar)
            {
                UByte* pVar = pRasterArg + (xVar - MinX) * numChannelsArg;
                for (unsigned jVar = 0; jVar < numChannelsArg; jVar++)
                *pVar++ = UByte(alphaVar);
            }
            xVar++;
        }

        if(numCellsVar && currCellVar->x > xVar)
        {
            alphaVar = calcAlpha(coverVar << (SubpixelShift + 1), thresholdArg);
            if (alphaVar)
            {
                memset(pRasterArg + (xVar - MinX) * numChannelsArg,
                alphaVar,
                (currCellVar->x - xVar) * numChannelsArg);
            }
        }
    }
}
