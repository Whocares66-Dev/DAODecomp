#ifndef INC_GRASTERIZER_H
#define INC_GRASTERIZER_H

#include "GTypes.h"
#include "GCompoundShape.h"

#ifdef GFC_MATH_H
#include GFC_MATH_H
#else
#include <math.h>
#endif
#include <string.h>

class GRasterizer;

class GRasterizer
{
    enum
    {
        SubpixelShift = 8,
        SubpixelScale = 1 << SubpixelShift,
        SubpixelMask = SubpixelScale - 1,

        AntiAliasShift = 8,
        AntiAliasScale = 1 << AntiAliasShift,
        AntiAliasMask = AntiAliasScale - 1,
        AntiAliasScale2 = AntiAliasScale * 2,
        AntiAliasMask2 = AntiAliasScale2 - 1
    };

  public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd
    };

    GRasterizer();

    void SetFillRule(FillRuleType fArg)
    {
        FillRule = fArg;
    }
    FillRuleType GetFillRule() const
    {
        return FillRule;
    }

    void SetGamma(GCoordType g);
    GCoordType GetGamma() const
    {
        return Gamma;
    }

    void Reset();
    void MoveTo(GCoordType x, GCoordType y);
    void LineTo(GCoordType x, GCoordType y);
    void ClosePolygon();

    void AddShape(const GCompoundShape &shape, GCoordType ratio = 1, int activeStyle = -1);

    void AddShapeScaled(const GCompoundShape &shape, GCoordType scaleX, GCoordType scaleY, GCoordType transX,
                        GCoordType transY, int activeStyle = -1);

    int GetMinX() const
    {
        return MinX;
    }
    int GetMinY() const
    {
        return MinY;
    }
    int GetMaxX() const
    {
        return MaxX;
    }
    int GetMaxY() const
    {
        return MaxY;
    }
    unsigned GetNumScanlines() const
    {
        return SortedYs.size();
    }

    bool SortCells();

    void SweepScanline(unsigned scanline, unsigned char *praster, unsigned numChannels = 1) const;

    void SweepScanlineThreshold(unsigned scanline, unsigned char *praster, unsigned numChannels = 1,
                                unsigned threshold = AntiAliasMask / 2) const;

  private:
    struct Cell
    {
        int x, y, Cover, Area;
    };

    struct SortedY
    {
        unsigned Start, Count;
    };

    void line(int x1, int y1, int x2, int y2);
    void horLine(int ey, int x1, int y1, int x2, int y2);

    GINLINE void setCurrCell(int x, int y)
    {
        if ((CurrCell.x - x) | (CurrCell.y - y))
        {
            if (CurrCell.Area | CurrCell.Cover)
            {
                Cells.add(CurrCell);
            }
            CurrCell.x = x;
            CurrCell.y = y;
            CurrCell.Cover = 0;
            CurrCell.Area = 0;
        }
    }

    GINLINE static bool cellXLess(const Cell *a, const Cell *b)
    {
        return a->x < b->x;
    }

    GINLINE unsigned calcAlpha(int area) const
    {
        int alpha = area >> (SubpixelShift * 2 + 1 - AntiAliasShift);

        if (alpha < 0)
            alpha = -alpha;
        if (FillRule == FillEvenOdd)
        {
            alpha &= AntiAliasMask2;
            if (alpha > AntiAliasScale)
                alpha = AntiAliasScale2 - alpha;
        }
        if (alpha > AntiAliasMask)
            alpha = AntiAliasMask;
        return GammaLut.size() ? GammaLut[alpha] : alpha;
    }

    GINLINE unsigned calcAlpha(int area, unsigned threshold) const
    {
        int alpha = area >> (SubpixelShift * 2 + 1 - AntiAliasShift);

        if (alpha < 0)
            alpha = -alpha;
        if (FillRule == FillEvenOdd)
        {
            alpha &= AntiAliasMask2;
            if (alpha > AntiAliasScale)
                alpha = AntiAliasScale2 - alpha;
        }
        return (alpha <= int(threshold)) ? 0 : AntiAliasMask;
    }

    FillRuleType FillRule;
    GCoordType Gamma;
    GPodVector<unsigned> GammaLut;
    GPodBVector<Cell, 10> Cells;
    GPodVector<Cell *> SortedCells;
    GPodVector<SortedY> SortedYs;
    Cell CurrCell;
    int MinX;
    int MinY;
    int MaxX;
    int MaxY;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
};

#endif
