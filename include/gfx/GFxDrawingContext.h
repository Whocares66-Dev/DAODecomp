#ifndef INC_GFXDRAWINGCONTEXT_H
#define INC_GFXDRAWINGCONTEXT_H

#include "GFxShape.h"
#include "GFxShapeWithStyles.h"
#include "GRenderer.h"

class GFxDrawingContext : public GRefCountBase<GFxDrawingContext>
{
  public:
    typedef GRenderer::Matrix Matrix;
    typedef GRenderer::Cxform Cxform;
    typedef GRenderer::BlendType BlendType;

  protected:
    GPtr<GFxShapeWithStyles> Shapes; // 0x009DBBD0: new GFxShapeWithStyles(0x1FE2) at +0x10
    GFxPathPacker PathPacker;
    GFxFillStyle FillStyle;
    GFxLineStyle LineStyle;
    bool NewShapeFlag;
    bool FreshLineStyle;

  public:
    GFxDrawingContext();
    ~GFxDrawingContext()
    {
    }

    bool AcquirePath(bool newShapeFlag);
    void AddPath();

    void SetNonZeroFill(bool fill);

    GFxFillStyle *SetNewFill();
    void SetFill(UInt rgba);

    void SetBitmapFill(GFxFillType fillType, GFxImageResource *pimageRes, const Matrix &mtx);

    void Clear();
    void ComputeBound(GRectF *pRect) const;

    GFxFillStyle *CreateLineComplexFill();

    void Display(GFxDisplayContext &context, const Matrix &mat, const Cxform &cx, BlendType blend, bool edgeAADisabled);

    void ResetFill();

    void MoveTo(Float x, Float y);
    void LineTo(Float x, Float y);
    void CurveTo(Float cx, Float cy, Float ax, Float ay);

    bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;

    void StartNewShape();
    void SetNoLine();
    void SetNoFill();

    void SetLineStyle(Float lineWidth, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                      GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins, Float miterLimit);
    bool SameLineStyle(Float lineWidth, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                       GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins,
                       Float miterLimit) const; // 0x009DB870
    // True when no line style is active (no styles yet, or the current path has none).
    bool HasNoLine() const; // 0x009DB930

    bool IsEmpty() const
    {
        return !Shapes || !Shapes->HasStyles();
    }
};

#endif
