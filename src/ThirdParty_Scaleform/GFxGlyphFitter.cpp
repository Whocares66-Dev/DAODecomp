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
    for (iVar = 0; iVar < GetNumContours(); ++iVar)
    {
        ContourType &cVar = Contours[iVar];
        if (cVar.NumVertices > 2)
        {
            const VertexType &v1Var = GetVertex(cVar, 0);
            const VertexType &v2Var = GetVertex(cVar, cVar.NumVertices - 1);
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

    for (iVar = 0; iVar < GetNumContours(); ++iVar)
    {
        const ContourType &cVar = GetContour(iVar);
        if (cVar.NumVertices > 2)
        {
            VertexType v1Var = GetVertex(cVar, cVar.NumVertices - 1);
            int sumVar = 0;
            for (jVar = 0; jVar < cVar.NumVertices; ++jVar)
            {
                const VertexType &v2Var = GetVertex(cVar, jVar);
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

// FUNCTION: 0x009F1170
void GFxGlyphFitter::detectEvents(FitDir dirArg)
{
    UInt iVar, jVar;
    int idxVar;
    int minCoordVar = (dirArg == FitX) ? MinX : MinY;

    Events.allocate((dirArg == FitX) ? MaxX - MinX + 1 : MaxY - MinY + 1);
    Events.zero();

    for (iVar = 0; iVar < GetNumContours(); ++iVar)
    {
        const ContourType &cVar = GetContour(iVar);
        if (cVar.NumVertices > 2)
        {
            Events[0] = DirCW | DirCCW;

            for (jVar = 0; jVar < cVar.NumVertices; ++jVar)
            {
                unsigned i2Var = (jVar + 1) % cVar.NumVertices;
                unsigned i3Var = (jVar + 2) % cVar.NumVertices;
                VertexType v1Var = GetVertex(cVar, jVar);
                VertexType v2Var = GetVertex(cVar, i2Var);
                VertexType v3Var = GetVertex(cVar, i3Var);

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

                if (!doneVar && v1Var.y == v2Var.y)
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

// FUNCTION: 0x009F13B0 GPodBVector<GFxGlyphFitter::VertexType,6>::add

static inline void SetGlyphPoint(GFxGlyphFitter::VertexType &point, int x, int y)
{
    point.x = SInt16(x);
    point.y = SInt16(y);
}

// FUNCTION: 0x009F13E0
void GFxGlyphFitter::MoveTo(int x, int y)
{
    ContourType contour;
    VertexType point;
    contour.NumVertices = 1;
    contour.StartVertex = Vertices.size();
    SetGlyphPoint(point, x, y);
    Contours.add(contour);
    Vertices.add(point);
}

// FUNCTION: 0x009F1470
void GFxGlyphFitter::LineTo(int x, int y)
{
    const VertexType &previous = Vertices.last();
    VertexType point;
    SetGlyphPoint(point, x, y);
    if (point.x != previous.x || point.y != previous.y)
    {
        Vertices.add(point);
        ++Contours.last().NumVertices;
    }
}

// FUNCTION: 0x009F1500
void GFxGlyphFitter::computeLerpRamp(FitDir dir, int unitsPerPixel, int middle, int lowerCaseTop, int upperCaseTop)
{
    LerpPairs.removeAll();
    VertexType pair;

    SetGlyphPoint(pair, -SnappedHeight * 4, -SnappedHeight * 4);
    LerpPairs.add(pair);

    int previousCoord = -32767;
    const int lowerTop = lowerCaseTop;
    const int upperTop = upperCaseTop;
    const int snappedLowerTop = snapToPixel(lowerTop + unitsPerPixel, unitsPerPixel);
    const int snappedUpperTop = snapToPixel(upperTop + unitsPerPixel, unitsPerPixel);
    const int minCoord = (dir == FitX) ? MinX : MinY;
    const int minDistance = unitsPerPixel + 1;

    for (unsigned i = 0; i < Events.size(); ++i)
    {
        const int coord = int(i) + minCoord;
        const UByte event = Events[i];

        if (coord <= middle || dir == FitX)
        {
            if ((event & DirCW) && coord > previousCoord + minDistance)
            {
                const int snapped = snapToPixel(coord + unitsPerPixel / 2 + 1, unitsPerPixel);
                if (LerpPairs.last().y != snapped)
                {
                    SetGlyphPoint(pair, coord, snapped);
                    LerpPairs.add(pair);
                }
                previousCoord = coord;
            }
        }
        else if (event & DirCCW)
        {
            if (upperTop)
            {
                if (coord >= upperTop && coord < upperTop + minDistance)
                {
                    if (coord <= previousCoord + minDistance || LerpPairs.last().y + unitsPerPixel >= snappedUpperTop)
                    {
                        LerpPairs.removeLast();
                    }
                    SetGlyphPoint(pair, coord, snappedUpperTop);
                    LerpPairs.add(pair);
                    previousCoord = coord;
                    continue;
                }
                if (coord >= lowerTop && coord < lowerTop + minDistance)
                {
                    if (coord <= previousCoord + minDistance || LerpPairs.last().y + unitsPerPixel >= snappedLowerTop)
                    {
                        LerpPairs.removeLast();
                    }
                    SetGlyphPoint(pair, coord, snappedLowerTop);
                    LerpPairs.add(pair);
                    previousCoord = coord;
                    continue;
                }
            }
            const int snapped = snapToPixel(coord + unitsPerPixel, unitsPerPixel);
            if (coord <= previousCoord + minDistance || LerpPairs.last().y + unitsPerPixel >= snapped)
            {
                LerpPairs.removeLast();
            }
            SetGlyphPoint(pair, coord, snapped);
            LerpPairs.add(pair);
            previousCoord = coord;
        }
    }

    SetGlyphPoint(pair, SnappedHeight * 4, SnappedHeight * 4);
    LerpPairs.add(pair);

    GPodVector<SInt16> &ramp = (dir == FitX) ? LerpRampX : LerpRampY;
    ramp.allocate(Events.size());

    VertexType left = LerpPairs[0];
    VertexType right = LerpPairs[1];
    unsigned nextPair = 2;
    for (unsigned i = 0; i < Events.size(); ++i)
    {
        const int coord = int(i) + minCoord;
        if (coord >= right.x && nextPair < LerpPairs.size())
        {
            left = right;
            right = LerpPairs[nextPair++];
        }
        ramp[i] = SInt16(left.y + (coord - left.x) * (right.y - left.y) / (right.x - left.x) - minCoord);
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
