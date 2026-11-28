#ifndef INC_GFxScale9Grid_H
#define INC_GFxScale9Grid_H

#include "GRefCount.h"
#include "GRenderer.h"
#include "GFxStyles.h"

struct GFxScale9Grid : public GNewOverrideBase
{
    Float x, y, w, h;
    const GFxScale9Grid &operator=(const GRectF &rArg)
    {
        x = rArg.Left;
        y = rArg.Top;
        w = rArg.Right - rArg.Left;
        h = rArg.Bottom - rArg.Top;
        return *this;
    }
};

class GCompoundShape;
struct GFxScale9GridInfo : public GRefCountBase<GFxScale9GridInfo>
{
    enum
    {
        KeySize = 19
    };

    struct ImgAdjust
    {
        Float x1, y1, x2, y2;
        GMatrix2D Matrix;
        ImgAdjust() : x1(1e30f), y1(1e30f), x2(-1e30f), y2(-1e30f)
        {
        }
    };

    GFxScale9Grid Scale9Grid;
    GMatrix2D S9gMatrix;
    GMatrix2D ShapeMatrix;
    Float PixelScale;
    GRectF Bounds;
    bool CanUseTiling;

    GRectF ResultingGrid;
    GMatrix2D InverseMatrix;
    GMatrix2D ResultingMatrices[9];
    GTL::garray<ImgAdjust> ImgAdjustments;

    GFxScale9GridInfo()
    {
    }
    GFxScale9GridInfo(const GFxScale9Grid *gr, const GMatrix2D &s9gMtx, const GMatrix2D &shapeMtx, Float pixelScale,
                      const GRectF &bounds) throw();

    void Compute();
    void Transform(Float *x, Float *y) const;
    GRectF AdjustBounds(const GRectF &bounds) const;
    void ComputeImgAdjustRects(const GCompoundShape &cs, const GFxFillStyle *pfillStyles, UPInt fillStylesNum);
    void ComputeImgAdjustMatrices();

    void MakeKey(Float *valuesArg) const
    {
        *valuesArg++ = Scale9Grid.x;
        *valuesArg++ = Scale9Grid.y;
        *valuesArg++ = Scale9Grid.w;
        *valuesArg++ = Scale9Grid.h;
        *valuesArg++ = S9gMatrix.M_[0][0];
        *valuesArg++ = S9gMatrix.M_[0][1];
        *valuesArg++ = S9gMatrix.M_[1][0];
        *valuesArg++ = S9gMatrix.M_[1][1];
        *valuesArg++ = ShapeMatrix.M_[0][0];
        *valuesArg++ = ShapeMatrix.M_[0][1];
        *valuesArg++ = ShapeMatrix.M_[0][2];
        *valuesArg++ = ShapeMatrix.M_[1][0];
        *valuesArg++ = ShapeMatrix.M_[1][1];
        *valuesArg++ = ShapeMatrix.M_[1][2];
        *valuesArg++ = PixelScale;
        *valuesArg++ = Bounds.Left;
        *valuesArg++ = Bounds.Top;
        *valuesArg++ = Bounds.Right;
        *valuesArg++ = Bounds.Bottom;
    }
};

class GFxDisplayContext;
class GFxFillStyle;
struct GFxTexture9Grid
{
    void Compute(const GFxScale9GridInfo &sg, const GRectF &clipRect, const GMatrix2D &textureMatrix,
                 Float scaleMultiplier, UInt fillStyleIdx);

    // 0x009D4E40: three stack arguments (ret 0xC); GFxMeshSet::Display 0x009D33E0
    // passes its matrix
    void Display(GFxDisplayContext &context, const GFxFillStyle &style, const GRenderer::Matrix &mat);

    void TransformPoint(UInt idx, const GMatrix2D &imageMatrix, const GMatrix2D &invDisplayMatrix,
                        Float scaleMultiplier, const GRectF &clipRect, Float x, Float y);

    // The game's layout (0x150 bytes): Display 0x009D4E40 passes +0x4 to
    // GRenderer::DrawBitmaps as the bitmap list and +0x148 as its size and count;
    // GFxMeshSet::Display 0x009D33E0 reads the fill style index at +0x14C.
    Float ScaleMultiplierInv;
    GRenderer::BitmapDesc Bitmaps[9];
    UInt NumBitmaps;
    UInt FillStyleIdx;
};

#endif
