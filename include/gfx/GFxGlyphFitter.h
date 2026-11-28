#ifndef INC_GFxGlyphFitter_H
#define INC_GFxGlyphFitter_H

#include "GContainers.h"

class GFxGlyphFitter
{
    enum DirType
    {
        DirCW = 1,
        DirCCW = 2
    };

    enum FitDir
    {
        FitX = 1,
        FitY = 2
    };

  public:
    struct VertexType
    {
        SInt16 x, y;
    };

    struct ContourType
    {
        UInt StartVertex;
        UInt NumVertices;
    };

    GFxGlyphFitter(int nominalFontHeightArg = 1024) : NominalFontHeight(nominalFontHeightArg)
    {
    }

    void SetNominalFontHeight(int heightArg)
    {
        NominalFontHeight = heightArg;
    }

    void Reset();
    void MoveTo(int x, int y);
    void LineTo(int x, int y);

    int ComputeTopY()
    {
        computeBounds();
        return MaxY;
    }
    void FitGlyph(int heightInPixels, int widthInPixels, int lowerCaseTop, int upperCaseTop);

    int GetNominalFontHeight() const
    {
        return NominalFontHeight;
    }
    int GetUnitsPerPixelX() const
    {
        return UnitsPerPixelX;
    }
    int GetUnitsPerPixelY() const
    {
        return UnitsPerPixelY;
    }
    int GetSnappedHeight() const
    {
        return SnappedHeight;
    }
    UInt GetNumContours() const
    {
        return Contours.size();
    }
    const ContourType &GetContour(UInt iArg) const
    {
        return Contours[iArg];
    }
    const VertexType &GetVertex(const ContourType &cArg, UInt iArg) const
    {
        return Vertices[cArg.StartVertex + iArg];
    }

    void SnapVertex(VertexType &vArg)
    {
        int iVar;

        iVar = vArg.y - MinY;
        if (iVar >= 0 && iVar < (int)LerpRampY.size())
        {
            vArg.y = LerpRampY[iVar] + MinY;
        }

        iVar = vArg.x - MinX;
        if (iVar >= 0 && iVar < (int)LerpRampX.size())
        {
            vArg.x = LerpRampX[iVar] + MinX;
        }
    }

  private:
    void removeDuplicateClosures();
    void computeBounds();
    void detectEvents(FitDir dir);
    void computeLerpRamp(FitDir dir, int unitsPerPixel, int middle, int lowerCaseTop, int upperCaseTop);
    int snapToPixel(int xArg, int unitsPerPixelArg)
    {
        return (xArg + SnappedHeight) / unitsPerPixelArg * unitsPerPixelArg - SnappedHeight;
    }

    int NominalFontHeight;
    GPodBVector<ContourType> Contours;
    GPodBVector<VertexType> Vertices;
    GPodVector<UByte> Events;
    GPodBVector<VertexType> LerpPairs;
    GPodVector<SInt16> LerpRampX;
    GPodVector<SInt16> LerpRampY;
    SInt16 MinX;
    SInt16 MinY;
    SInt16 MaxX;
    SInt16 MaxY;
    DirType Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
};

#endif
