#ifndef INC_GFXSTYLES_H
#define INC_GFXSTYLES_H

#include "GFxMovieDef.h"

class GFxGradientRecord;
class GFxBaseFillStyle;
class GFxFillStyle;
class GFxLineStyle;

class GFxStream;

class GFxImageResource;

enum GFxFillType
{
    GFxFill_Solid = 0x00,
    GFxFill_LinearGradient = 0x10,
    GFxFill_RadialGradient = 0x12,
    GFxFill_FocalPointGradient = 0x13,
    GFxFill_TiledSmoothImage = 0x40,
    GFxFill_ClippedSmoothImage = 0x41,
    GFxFill_TiledImage = 0x42,
    GFxFill_ClippedImage = 0x43,

    GFxFill_Gradient_TestBit = 0x10,
    GFxFill_Image_TestBit = 0x40,
};

#ifndef GFX_GRADIENT_SIZE_DEFAULT
#define GFX_GRADIENT_SIZE_DEFAULT 64
#endif

#ifndef GFC_OS_PSP
#define GFX_ADAPTIVE_GRADIENT_SIZE
#endif

class GFxGradientRecord
{
  public:
    GFxGradientRecord();
    void Read(GFxLoadProcess *p, GFxTagType tagType);

    UByte Ratio;
    GColor Color;

    size_t GetHashCode() const
    {
        return Ratio ^ (Color.Raw ^ (Color.Raw >> 16));
    }

    bool operator==(const GFxGradientRecord &otherArg) const
    {
        return (Ratio == otherArg.Ratio) && (Color == otherArg.Color);
    }
    bool operator!=(const GFxGradientRecord &otherArg) const
    {
        return !operator==(otherArg);
    }
};

class GFxGradientData : public GRefCountBase<GFxGradientData>
{
    bool LinearRGB;
    UByte Type;
    UInt16 RecordCount;

    GFxGradientRecord *pRecords;

    Float FocalRatio;

  public:
    GFxGradientData(GFxFillType type, UInt16 recordCount = 0, bool linearRgb = 0);
    ~GFxGradientData();

    bool SetRecordCount(UInt16 count);
    inline UInt16 GetRecordCount() const
    {
        return RecordCount;
    }

    inline void SetFocalRatio(Float ratioArg)
    {
        FocalRatio = ratioArg;
    }
    inline Float GetFocalRatio() const
    {
        return FocalRatio;
    }

    bool IsLinearRGB() const
    {
        return LinearRGB;
    }
    void SetLinearRGB(bool lrgbArg)
    {
        LinearRGB = lrgbArg;
    }

    GFxFillType GetFillType() const
    {
        return (GFxFillType)Type;
    }

    GFxGradientRecord &operator[](UInt indexArg)
    {
        GASSERT(indexArg < RecordCount);
        return pRecords[indexArg];
    }
    const GFxGradientRecord &operator[](UInt indexArg) const
    {
        GASSERT(indexArg < RecordCount);
        return pRecords[indexArg];
    }

    size_t GetHashCode() const;

    bool operator==(const GFxGradientData &other) const;

    GFxResourceData CreateGradientResourceData();
    GFxResourceKey CreateGradientKey();

    GImage *CreateGradientImage(GFxGradientParams *pparams) const;
    UInt ComputeRadialGradientImageSize(GFxGradientParams *pparams) const;

    GFxImageResource *CreateImageResource(GFxResourceWeakLib *plib, GFxGradientParams *pparams,
                                          GFxImageCreator *pimageCreator, GFxRenderConfig *prconfig, GFxLog *plog,
                                          bool threadedLoading);
};

class GFxFillStyle : public GNewOverrideBase
{
  public:
    GFxFillStyle();
    GFxFillStyle(const GFxFillStyle &other);
    ~GFxFillStyle();

    enum FillFlagConstants
    {
        FF_LinearRGB = 0x01,
        FF_HasAlpha = 0x02
    };

    void Read(GFxLoadProcess *p, GFxTagType tagType);

    void Apply(const GFxDisplayContext &dc, Float scaleMultiplier, const GRenderer::Matrix *s9gImgAdjust) const;

    bool GetFillTexture(GRenderer::FillTexture *ptexture, const GFxDisplayContext &dc, Float scaleMultiplier,
                        const GRenderer::Matrix *s9gImgAdjust) const;

    bool CanBlend() const
    {
        return (FillFlags & FF_HasAlpha) != 0;
    }
    bool IsLinearRGB() const
    {
        return (FillFlags & FF_LinearRGB) != 0;
    }

    GFxFillType GetType() const
    {
        return (GFxFillType)Type;
    }
    bool IsSolidFill() const
    {
        return (Type == GFxFill_Solid);
    }
    bool IsGradientFill() const
    {
        return (Type & GFxFill_Gradient_TestBit) != 0;
    }
    bool IsImageFill() const
    {
        return (Type & GFxFill_Image_TestBit) != 0;
    }
    bool IsClippedImageFill() const
    {
        return Type == GFxFill_ClippedSmoothImage || Type == GFxFill_ClippedImage;
    }
    bool IsTiledImageFill() const
    {
        return Type == GFxFill_TiledSmoothImage || Type == GFxFill_TiledImage;
    }

    GColor GetColor() const
    {
        GASSERT(IsSolidFill());
        return GColor(RawColor);
    }
    void SetColor(GColor newColorArg)
    {
        GASSERT(IsSolidFill());
        RawColor = newColorArg.Raw;
    }

    GFxGradientData *GetGradientData() const
    {
        GASSERT(IsGradientFill());
        return pGradientData;
    }

    const GRenderer::Matrix &GetImageMatrix() const
    {
        return ImageMatrix;
    }

    GFxFillStyle &operator=(const GFxFillStyle &src);

    void SetFillType(GFxFillType type);

    void SetImageFill(GFxFillType fillType, GFxImageResource *pimage, const GRenderer::Matrix &mtx);

    void SetGradientFill(GFxFillType fillType, GFxGradientData *pgradientData, const GRenderer::Matrix &mtx);

    void SetImageMatrix(const GRenderer::Matrix &mtxArg)
    {
        ImageMatrix = mtxArg;
    }

    void SetLerp(const GFxFillStyle &a, const GFxFillStyle &b, Float t);

  private:
    friend class GFxMorphCharacterDef;

    UByte Type;
    UByte FillFlags;

    union {
        UInt32 RawColor;
        GFxGradientData *pGradientData;
    };

    GFxResourcePtr<GFxImageResource> pImage;

    GRenderer::Matrix ImageMatrix;
};

class GFxLineStyle
{
    friend class GFxMorphCharacterDef;

    UInt16 Width;
    GColor Color;
    GFxFillStyle *pComplexFill;

    UInt16 StyleFlags;

#ifndef GFC_NO_FXPLAYER_STROKER
    Float MiterSize;
#endif

  public:
    GFxLineStyle();
    GFxLineStyle(const GFxLineStyle &other);
    virtual ~GFxLineStyle();

    GFxLineStyle &operator=(const GFxLineStyle &src);

    void Read(GFxLoadProcess *p, GFxTagType tagType);
    virtual void Apply(GRenderer *prenderer) const;

    bool CanBlend() const
    {
        return (!pComplexFill) ? (Color.GetAlpha() < 255) : pComplexFill->CanBlend();
    }

    enum LineStyle
    {
        LineFlag_StrokeHinting = 0x0001,

        LineScaling_Normal = 0x0000,
        LineScaling_Horizontal = 0x0002,
        LineScaling_Vertical = 0x0004,
        LineScaling_None = 0x0006,
        LineScaling_Mask = 0x0006,

        LineFlag_ComplexFill = 0x0008,

        LineJoin_Round = 0x0000,
        LineJoin_Bevel = 0x0010,
        LineJoin_Miter = 0x0020,
        LineJoin_Mask = 0x0030,

        LineCap_Round = 0x0000,
        LineCap_None = 0x0040,
        LineCap_Square = 0x0080,
        LineCap_Mask = 0x00C0,

        LineEndCap_Round = 0x0000,
        LineEndCap_None = 0x0100,
        LineEndCap_Square = 0x0200,
        LineEndCap_Mask = 0x0300,
        LineEndCap_ShiftToCap = 2
    };

    void SetWidth(UInt16 wArg)
    {
        Width = wArg;
    }
    void SetColor(GColor cArg)
    {
        Color = cArg;
    }
    void SetComplexFill(const GFxFillStyle &f);
    GFxFillStyle *CreateComplexFill();

#ifndef GFC_NO_FXPLAYER_STROKER
    void SetJoin(LineStyle sArg)
    {
        StyleFlags = UInt16((StyleFlags & ~LineJoin_Mask) | (sArg & LineJoin_Mask));
    }

    void SetStartCap(LineStyle sArg)
    {
        StyleFlags = UInt16((StyleFlags & ~LineCap_Mask) | (sArg & LineCap_Mask));
    }

    void SetEndCap(LineStyle sArg)
    {
        StyleFlags = UInt16((StyleFlags & ~LineEndCap_Mask) | ((sArg << LineEndCap_ShiftToCap) & LineEndCap_Mask));
    }

    void SetCaps(LineStyle sArg)
    {
        SetStartCap(sArg);
        SetEndCap(sArg);
    }

    void SetScaling(LineStyle sArg)
    {
        StyleFlags = UInt16((StyleFlags & ~LineScaling_Mask) | (sArg & LineScaling_Mask));
    }

    void SetHinting(bool hintingArg)
    {
        StyleFlags &= ~LineFlag_StrokeHinting;
        if (hintingArg)
            StyleFlags |= LineFlag_StrokeHinting;
    }

    void SetMiterSize(Float sArg)
    {
        MiterSize = sArg;
    }
#endif

    UInt16 GetWidth() const
    {
        return Width;
    }
    GColor GetColor() const
    {
        return Color;
    }
    bool HasComplexFill() const
    {
        return pComplexFill != 0;
    }
    GFxFillStyle *GetComplexFill() const
    {
        return pComplexFill;
    }

#ifndef GFC_NO_FXPLAYER_STROKER
    UInt16 GetStyle() const
    {
        return StyleFlags;
    }
    LineStyle GetStartCap() const
    {
        return (LineStyle)(StyleFlags & LineCap_Mask);
    }
    LineStyle GetEndCap() const
    {
        return (LineStyle)((StyleFlags & LineEndCap_Mask) >> LineEndCap_ShiftToCap);
    }
    LineStyle GetJoin() const
    {
        return (LineStyle)(StyleFlags & LineJoin_Mask);
    }
    LineStyle GetScaling() const
    {
        return (LineStyle)(StyleFlags & LineScaling_Mask);
    }
    bool GetStrokeHinting()
    {
        return (StyleFlags & LineFlag_StrokeHinting) != 0;
    }

    Float GetMiterSize() const
    {
        return MiterSize;
    }

    Float GetStrokeExtent() const
    {
        return (1.0f / 10.0f) * MiterSize * Width;
    }

#else

    Float GetStrokeExtent() const
    {
        return (1.0f / 10.0f) * Width;
    }
#endif
};

#endif
