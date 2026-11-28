#ifndef INC_GFxGlyphParam_H
#define INC_GFxGlyphParam_H

#include <math.h>
#include "GTypes.h"
#include "GFxFilterDesc.h"

class GFxFontResource;

struct GFxGlyphParam
{
    GFxFontResource *pFont;
    UInt16 GlyphIndex;

    UInt8 FontSize;
    UInt8 Flags;
    UInt8 BlurX;
    UInt8 BlurY;
    UInt8 BlurStrength;
    SInt8 Outline;

    enum FlagsType
    {
        OptRead = 0x01,
        AutoFit = 0x02,
        Stretch = 0x04,
        FauxBold = 0x08,
        FauxItalic = 0x10,
        KnockOut = 0x20,
        HideObject = 0x40,
        FineBlur = 0x80
    };

    static Float GetMaxBlur()
    {
        return 15.75f;
    }
    static Float GetMaxOutline()
    {
        return 15.75f;
    }
    static Float GetMinOutline()
    {
        return -15.75f;
    }

    void Clear()
    {
        pFont = 0;
        GlyphIndex = 0;
        FontSize = 0;
        Flags = 0;
        BlurX = 0;
        BlurY = 0;
        BlurStrength = 0;
        Outline = 0;
    }

    UInt GetFontSize() const
    {
        return FontSize;
    }
    bool IsOptRead() const
    {
        return (Flags & OptRead) != 0;
    }
    bool IsAutoFit() const
    {
        return (Flags & AutoFit) != 0;
    }
    UInt GetStretch() const
    {
        return (Flags & Stretch) ? 3 : 1;
    }
    bool IsFauxBold() const
    {
        return (Flags & FauxBold) != 0;
    }
    bool IsFauxItalic() const
    {
        return (Flags & FauxItalic) != 0;
    }
    bool IsKnockOut() const
    {
        return (Flags & KnockOut) != 0;
    }
    bool IsHiddenObject() const
    {
        return (Flags & HideObject) != 0;
    }
    bool IsFineBlur() const
    {
        return (Flags & FineBlur) != 0;
    }
    Float GetBlurX() const
    {
        return Float(BlurX) / 16.0f;
    }
    Float GetBlurY() const
    {
        return Float(BlurY) / 16.0f;
    }
    Float GetBlurStrength() const
    {
        return Float(BlurStrength) / 16.0f;
    }
    Float GetOutline() const
    {
        return Float(Outline) / 8.0f;
    }

    void SetFontSize(UInt sArg)
    {
        FontSize = UInt8(sArg);
    }
    void SetOptRead(bool fArg)
    {
        if (fArg)
            Flags |= OptRead;
        else
            Flags &= ~OptRead;
    }
    void SetAutoFit(bool fArg)
    {
        if (fArg)
            Flags |= AutoFit;
        else
            Flags &= ~AutoFit;
    }
    void SetStretch(bool fArg)
    {
        if (fArg)
            Flags |= Stretch;
        else
            Flags &= ~Stretch;
    }
    void SetFauxBold(bool fArg)
    {
        if (fArg)
            Flags |= FauxBold;
        else
            Flags &= ~FauxBold;
    }
    void SetFauxItalic(bool fArg)
    {
        if (fArg)
            Flags |= FauxItalic;
        else
            Flags &= ~FauxItalic;
    }
    void SetKnockOut(bool fArg)
    {
        if (fArg)
            Flags |= KnockOut;
        else
            Flags &= ~KnockOut;
    }
    void SetHideObject(bool fArg)
    {
        if (fArg)
            Flags |= HideObject;
        else
            Flags &= ~HideObject;
    }
    void SetFineBlur(bool fArg)
    {
        if (fArg)
            Flags |= FineBlur;
        else
            Flags &= ~FineBlur;
    }
    void SetBlurX(Float vArg)
    {
        BlurX = UInt8(vArg * 16.0f + 0.5f);
    }
    void SetBlurY(Float vArg)
    {
        BlurY = UInt8(vArg * 16.0f + 0.5f);
    }
    void SetBlurStrength(Float vArg)
    {
        BlurStrength = UInt8(vArg * 16.0f + 0.5f);
    }
    void SetOutline(Float vArg)
    {
        Outline = SInt8(floorf(vArg * 8.0f + 0.5f));
    }

    size_t operator()(const GFxGlyphParam &keyArg) const
    {
        return (((size_t)keyArg.pFont) >> 6) ^ (size_t)keyArg.pFont ^ (size_t)keyArg.GlyphIndex ^
               (size_t)keyArg.FontSize ^ (size_t)keyArg.Flags ^ (size_t)keyArg.BlurX ^ ((size_t)keyArg.BlurY << 1) ^
               (size_t)keyArg.BlurStrength ^ (((size_t)keyArg.Outline) & 0xFF);
    }

    bool operator==(const GFxGlyphParam &keyArg) const
    {
        return pFont == keyArg.pFont && GlyphIndex == keyArg.GlyphIndex && FontSize == keyArg.FontSize &&
               Flags == keyArg.Flags && BlurX == keyArg.BlurX && BlurY == keyArg.BlurY &&
               BlurStrength == keyArg.BlurStrength && Outline == keyArg.Outline;
    }

    bool operator!=(const GFxGlyphParam &keyArg) const
    {
        return !(*this == keyArg);
    }
};

struct GFxTextFieldParam
{
    enum
    {
        ShadowDisabled = 0x01
    };

    GFxGlyphParam TextParam;
    GFxGlyphParam ShadowParam;
    GColor ShadowColor;
    SInt16 ShadowOffsetX;
    SInt16 ShadowOffsetY;

    void Clear()
    {
        TextParam.Clear();
        ShadowParam.Clear();
        ShadowColor = 0;
        ShadowOffsetX = 0;
        ShadowOffsetY = 0;
    }

    GFxTextFieldParam()
    {
        Clear();
    }

    bool operator==(const GFxTextFieldParam &keyArg) const
    {
        return TextParam == keyArg.TextParam && ShadowParam == keyArg.ShadowParam &&
               ShadowColor == keyArg.ShadowColor && ShadowOffsetX == keyArg.ShadowOffsetX &&
               ShadowOffsetY == keyArg.ShadowOffsetY;
    }

    bool operator!=(const GFxTextFieldParam &keyArg) const
    {
        return !(*this == keyArg);
    }

    void LoadFromTextFilter(const GFxTextFilter &filterArg)
    {
        TextParam.BlurX = filterArg.BlurX;
        TextParam.BlurY = filterArg.BlurY;
        TextParam.Flags = GFxGlyphParam::FineBlur;
        TextParam.BlurStrength = filterArg.BlurStrength;

        if ((filterArg.ShadowFlags & ShadowDisabled) == 0)
        {
            ShadowParam.Flags = UInt8(filterArg.ShadowFlags & ~ShadowDisabled);
            ShadowParam.BlurX = filterArg.ShadowBlurX;
            ShadowParam.BlurY = filterArg.ShadowBlurY;
            ShadowParam.BlurStrength = filterArg.ShadowStrength;

            ShadowColor = filterArg.ShadowColor;
            ShadowOffsetX = filterArg.ShadowOffsetX;
            ShadowOffsetY = filterArg.ShadowOffsetY;
        }
    }
};

#endif
