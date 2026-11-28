// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxGlyphFitter.h"

#if defined(GFC_CC_MWERKS) && defined(GFC_OS_PS2)
#pragma optimization_level 0
#endif

// FUNCTION: 0x009F0EF0
void GFxGlyphFitter::Reset()
{
    Contours.removeAll();
    Vertices.removeAll();
    LerpRampX.removeAll();
    LerpRampY.removeAll();
}

// FUNCTION: 0x009F0F00
void GFxGlyphFitter::removeDuplicateClosures()
{
    UInt iVar;
    for (iVar = 0; iVar < Contours.size(); ++iVar)
    {
        ContourType &cVar = Contours[iVar];
        if (cVar.NumVertices > 2)
        {
            const VertexType &v1Var = Vertices[cVar.StartVertex];
            const VertexType &v2Var = Vertices[cVar.StartVertex + cVar.NumVertices - 1];
            if (v1Var.x == v2Var.x && v1Var.y == v2Var.y)
            {
                --cVar.NumVertices;
            }
        }
    }
}

// FUNCTION: 0x009F0F80
void GFxGlyphFitter::computeBounds()
{
    UInt iVar, jVar;

    SInt16 minXVar = 32767;
    SInt16 minYVar = 32767;
    SInt16 maxXVar = -32767;
    SInt16 maxYVar = -32767;

    MinX = 32767;
    MinY = 32767;
    MaxX = -32767;
    MaxY = -32767;

    for (iVar = 0; iVar < Contours.size(); ++iVar)
    {
        const ContourType &cVar = Contours[iVar];
        if (cVar.NumVertices > 2)
        {
            VertexType v1Var = Vertices[cVar.StartVertex + cVar.NumVertices - 1];
            int sumVar = 0;
            for (jVar = 0; jVar < cVar.NumVertices; ++jVar)
            {
                const VertexType &v2Var = Vertices[cVar.StartVertex + jVar];
                if (v2Var.x < minXVar)
                    minXVar = v2Var.x;
                if (v2Var.y < minYVar)
                    minYVar = v2Var.y;
                if (v2Var.x > maxXVar)
                    maxXVar = v2Var.x;
                if (v2Var.y > maxYVar)
                    maxYVar = v2Var.y;
                sumVar += v1Var.x * v2Var.y - v1Var.y * v2Var.x;
                v1Var = v2Var;
            }

            if (minXVar < MinX || minYVar < MinY || maxXVar > MaxX || maxYVar > MaxY)
            {
                MinX = minXVar;
                MinY = minYVar;
                MaxX = maxXVar;
                MaxY = maxYVar;
                Direction = (sumVar > 0) ? DirCCW : DirCW;
            }
        }
    }
}

// FUNCTION: 0x009F1100 GPodBVector<GFxGlyphFitter::VertexType,6>::allocateBlock
template void GPodBVector<GFxGlyphFitter::VertexType>::allocateBlock(unsigned);

// FUNCTION: 0x009F1170
void GFxGlyphFitter::detectEvents(FitDir dirArg)
{
    UInt iVar, jVar;
    int idxVar;
    int minCoordVar = (dirArg == FitX) ? MinX : MinY;

    Events.allocate((dirArg == FitX) ? MaxX - MinX + 1 : MaxY - MinY + 1);
    Events.zero();

    for (iVar = 0; iVar < Contours.size(); ++iVar)
    {
        const ContourType &cVar = Contours[iVar];
        if (cVar.NumVertices > 2)
        {
            Events[0] = DirCW | DirCCW;

            for (jVar = 0; jVar < cVar.NumVertices; ++jVar)
            {
                unsigned i1Var = jVar;
                unsigned i2Var = (jVar + 1) % cVar.NumVertices;
                unsigned i3Var = (jVar + 2) % cVar.NumVertices;
                VertexType v1Var = Vertices[cVar.StartVertex + i1Var];
                VertexType v2Var = Vertices[cVar.StartVertex + i2Var];
                VertexType v3Var = Vertices[cVar.StartVertex + i3Var];

                if (dirArg == FitX)
                {
                    SInt16 tVar;
                    tVar = v1Var.x;
                    v1Var.x = -v1Var.y;
                    v1Var.y = tVar;
                    tVar = v2Var.x;
                    v1Var.x = -v2Var.y;
                    v2Var.y = tVar;
                    tVar = v3Var.x;
                    v1Var.x = -v3Var.y;
                    v3Var.y = tVar;
                }

                bool doneVar = false;
                if ((v1Var.y >= v2Var.y && v3Var.y >= v2Var.y) || (v1Var.y <= v2Var.y && v3Var.y <= v2Var.y))
                {

                    idxVar = v2Var.y - minCoordVar;
                    if (v1Var.x <= v2Var.x && v2Var.x <= v3Var.x)
                    {
                        Events[idxVar] |= (Direction == DirCW) ? DirCCW : DirCW;
                        doneVar = true;
                    }
                    if (v1Var.x >= v2Var.x && v2Var.x >= v3Var.x)
                    {
                        Events[idxVar] |= (Direction == DirCW) ? DirCW : DirCCW;
                        doneVar = true;
                    }
                }

                if (!doneVar)
                {
                    if (v1Var.y == v2Var.y)
                    {

                        idxVar = v2Var.y - minCoordVar;
                        if (v1Var.x < v2Var.x)
                            Events[idxVar] |= (Direction == DirCW) ? DirCCW : DirCW;

                        if (v1Var.x > v2Var.x)
                            Events[idxVar] |= (Direction == DirCW) ? DirCW : DirCCW;
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x009F13B0 GPodBVector<GFxGlyphFitter::VertexType,6>::add
template void GPodBVector<GFxGlyphFitter::VertexType>::add(const GFxGlyphFitter::VertexType &);

// FUNCTION: 0x009F13E0
void GFxGlyphFitter::MoveTo(int xArg, int yArg)
{
    ContourType cVar;
    VertexType vVar;
    cVar.NumVertices = 1;
    cVar.StartVertex = Vertices.size();
    vVar.x = SInt16(xArg);
    vVar.y = SInt16(yArg);
    Contours.add(cVar);
    Vertices.add(vVar);
}

// FUNCTION: 0x009F1470
void GFxGlyphFitter::LineTo(int xArg, int yArg)
{
    const VertexType &pvVar = Vertices.last();
    VertexType tvVar;
    tvVar.x = SInt16(xArg);
    tvVar.y = SInt16(yArg);
    if (tvVar.x != pvVar.x || tvVar.y != pvVar.y)
    {
        Vertices.add(tvVar);
        ++Contours.last().NumVertices;
    }
}

// FUNCTION: 0x009F1500
void GFxGlyphFitter::computeLerpRamp(FitDir dirArg, int unitsPerPixelArg, int middleArg, int lowerCaseTopArg,
                                     int upperCaseTopArg)
{
    LerpPairs.removeAll();
    VertexType lerpPairVar;

    lerpPairVar.x = SInt16(-SnappedHeight * 4);
    lerpPairVar.y = SInt16(-SnappedHeight * 4);
    LerpPairs.add(lerpPairVar);

    int revVar = -32767;
    int top1Var = lowerCaseTopArg;
    int top2Var = upperCaseTopArg;
    int top1sVar = snapToPixel(top1Var + unitsPerPixelArg, unitsPerPixelArg);
    int top2sVar = snapToPixel(top2Var + unitsPerPixelArg, unitsPerPixelArg);
    int yVar, snappedVar;
    int minCoordVar = (dirArg == FitX) ? MinX : MinY;
    int minDistVar = unitsPerPixelArg + 1;
    UByte eventVar;

    unsigned iVar;

    for (iVar = 0; iVar < Events.size(); ++iVar)
    {
        yVar = int(iVar) + minCoordVar;
        eventVar = Events[iVar];

        if (yVar <= middleArg || dirArg == FitX)
        {

            if (eventVar & DirCW)
            {
                if (yVar > revVar + minDistVar)
                {
                    snappedVar = snapToPixel(yVar + unitsPerPixelArg / 2 + 1, unitsPerPixelArg);
                    if (LerpPairs.last().y != snappedVar)
                    {
                        lerpPairVar.x = (SInt16)yVar;
                        lerpPairVar.y = (SInt16)snappedVar;
                        LerpPairs.add(lerpPairVar);
                    }
                    revVar = yVar;
                }
            }
        }
        else
        {

            if (eventVar & DirCCW)
            {
                bool doneVar = false;
                if (top2Var)
                {
                    if (yVar >= top2Var && yVar < top2Var + minDistVar)
                    {
                        if (yVar <= revVar + minDistVar || LerpPairs.last().y + unitsPerPixelArg >= top2sVar)
                        {
                            LerpPairs.removeLast();
                        }
                        lerpPairVar.x = (SInt16)yVar;
                        lerpPairVar.y = (SInt16)top2sVar;
                        LerpPairs.add(lerpPairVar);
                        revVar = yVar;
                        doneVar = true;
                    }
                    else if (yVar >= top1Var && yVar < top1Var + minDistVar)
                    {
                        if (yVar <= revVar + minDistVar || LerpPairs.last().y + unitsPerPixelArg >= top1sVar)
                        {
                            LerpPairs.removeLast();
                        }
                        lerpPairVar.x = (SInt16)yVar;
                        lerpPairVar.y = (SInt16)top1sVar;
                        LerpPairs.add(lerpPairVar);
                        revVar = yVar;
                        doneVar = true;
                    }
                }
                if (!doneVar)
                {
                    snappedVar = snapToPixel(yVar + unitsPerPixelArg, unitsPerPixelArg);
                    if (yVar <= revVar + minDistVar || LerpPairs.last().y + unitsPerPixelArg >= snappedVar)
                    {
                        LerpPairs.removeLast();
                    }
                    lerpPairVar.x = (SInt16)yVar;
                    lerpPairVar.y = (SInt16)snappedVar;
                    LerpPairs.add(lerpPairVar);
                    revVar = yVar;
                }
            }
        }
    }

    lerpPairVar.x = SInt16(SnappedHeight * 4);
    lerpPairVar.y = SInt16(SnappedHeight * 4);
    LerpPairs.add(lerpPairVar);

    GPodVector<SInt16> &rampVar = (dirArg == FitX) ? LerpRampX : LerpRampY;
    rampVar.allocate(Events.size());

    VertexType v1Var = LerpPairs[0];
    VertexType v2Var = LerpPairs[1];
    unsigned topIdxVar = 2;
    for (iVar = 0; iVar < Events.size(); ++iVar)
    {
        yVar = int(iVar) + minCoordVar;
        if (yVar >= v2Var.x && topIdxVar < LerpPairs.size())
        {
            v1Var = v2Var;
            v2Var = LerpPairs[topIdxVar++];
        }
        rampVar[iVar] = SInt16(v1Var.y + (yVar - v1Var.x) * (v2Var.y - v1Var.y) / (v2Var.x - v1Var.x) - minCoordVar);
    }
}

// FUNCTION: 0x009F18D0
void GFxGlyphFitter::FitGlyph(int heightInPixelsArg, int widthInPixelsArg, int lowerCaseTopArg, int upperCaseTopArg)
{
    UnitsPerPixelX = widthInPixelsArg ? NominalFontHeight / widthInPixelsArg : 1;
    UnitsPerPixelY = heightInPixelsArg ? NominalFontHeight / heightInPixelsArg : 1;
    SnappedHeight = NominalFontHeight / UnitsPerPixelY * UnitsPerPixelY;

    if (heightInPixelsArg || widthInPixelsArg)
    {
        removeDuplicateClosures();
        computeBounds();
        if (heightInPixelsArg && MaxY > MinY)
        {
            detectEvents(FitY);
            computeLerpRamp(FitY, UnitsPerPixelY, MinY + (MaxY - MinY) / 3, lowerCaseTopArg, upperCaseTopArg);
        }
        if (widthInPixelsArg && MaxY > MinY)
        {
            detectEvents(FitX);
            computeLerpRamp(FitX, UnitsPerPixelX, MinX + (MaxX - MinX) / 3, 0, 0);
        }
    }
}
