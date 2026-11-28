#ifndef INC_TEXT_GFXTEXTHIGHLIGHT_H
#define INC_TEXT_GFXTEXTHIGHLIGHT_H

#include "../GTLTypes.h"
#include "../GRange.h"
#include "../GColor.h"

class GFxTextHighlighter;
class GFxTextLineBuffer;
class GFxTextCompositionString;

#define GFX_TOPMOST_HIGHLIGHTING_INDEX INT_MAX
#define GFX_WIDECURSOR_HIGHLIGHTING_INDEX (GFX_TOPMOST_HIGHLIGHTING_INDEX - 1)
#define GFX_COMPOSSTR_HIGHLIGHTING_INDEX (GFX_TOPMOST_HIGHLIGHTING_INDEX - 7)

struct GFxTextHighlightInfo : public GNewOverrideBase
{
    enum UnderlineStyle
    {
        Underline_None = 0,
        Underline_Single = 1,
        Underline_Thick = 2,
        Underline_Dotted = 3,
        Underline_DitheredSingle = 4,
        Underline_DitheredThick = 5
    };
    enum
    {
        Flag_UnderlineStyle = 0x7,
        Flag_Background = 0x8,
        Flag_TextColor = 0x10,
        Flag_UnderlineColor = 0x20
    };
    GColor BackgroundColor;
    GColor TextColor;
    GColor UnderlineColor;
    UByte Flags;

    GFxTextHighlightInfo()
    {
        Reset();
    }
    GFxTextHighlightInfo(UnderlineStyle stArg)
    {
        Reset();
        SetUnderlineStyle(stArg);
    }

    void Reset()
    {
        Flags = 0;
    }
    void Append(const GFxTextHighlightInfo &mergee);
    void Prepend(const GFxTextHighlightInfo &mergee);
    bool IsEqualWithFlags(const GFxTextHighlightInfo &right, UInt flags);

    void SetSingleUnderline()
    {
        SetUnderlineStyle(Underline_Single);
    }
    bool IsSingleUnderline() const
    {
        return GetUnderlineStyle() == Underline_Single;
    }

    void SetThickUnderline()
    {
        SetUnderlineStyle(Underline_Thick);
    }
    bool IsThickUnderline() const
    {
        return GetUnderlineStyle() == Underline_Thick;
    }

    void SetDottedUnderline()
    {
        SetUnderlineStyle(Underline_Dotted);
    }
    bool IsDottedUnderline() const
    {
        return GetUnderlineStyle() == Underline_Dotted;
    }

    void SetDitheredSingleUnderline()
    {
        SetUnderlineStyle(Underline_DitheredSingle);
    }
    bool IsDitheredSingleUnderline() const
    {
        return GetUnderlineStyle() == Underline_DitheredSingle;
    }

    void SetDitheredThickUnderline()
    {
        SetUnderlineStyle(Underline_DitheredThick);
    }
    bool IsDitheredThickUnderline() const
    {
        return GetUnderlineStyle() == Underline_DitheredThick;
    }

    UnderlineStyle GetUnderlineStyle() const
    {
        return UnderlineStyle(Flags & Flag_UnderlineStyle);
    }
    bool HasUnderlineStyle() const
    {
        return GetUnderlineStyle() != 0;
    }
    void ClearUnderlineStyle()
    {
        Flags &= ~Flag_UnderlineStyle;
    }
    void SetUnderlineStyle(UnderlineStyle usArg)
    {
        ClearUnderlineStyle();
        Flags |= (usArg & Flag_UnderlineStyle);
    }

    void SetBackgroundColor(const GColor &backgrArg)
    {
        Flags |= Flag_Background;
        BackgroundColor = backgrArg;
    }
    GColor GetBackgroundColor() const
    {
        return (HasBackgroundColor()) ? BackgroundColor : GColor(0, 0, 0, 0);
    }
    void ClearBackgroundColor()
    {
        Flags &= (~Flag_Background);
    }
    bool HasBackgroundColor() const
    {
        return (Flags & Flag_Background) != 0;
    }

    void SetTextColor(const GColor &colorArg)
    {
        Flags |= Flag_TextColor;
        TextColor = colorArg;
    }
    GColor GetTextColor() const
    {
        return (HasTextColor()) ? TextColor : GColor(0, 0, 0, 0);
    }
    void ClearTextColor()
    {
        Flags &= (~Flag_TextColor);
    }
    bool HasTextColor() const
    {
        return (Flags & Flag_TextColor) != 0;
    }

    void SetUnderlineColor(const GColor &colorArg)
    {
        Flags |= Flag_UnderlineColor;
        UnderlineColor = colorArg;
    }
    GColor GetUnderlineColor() const
    {
        return (HasUnderlineColor()) ? UnderlineColor : GColor(0, 0, 0, 0);
    }
    void ClearUnderlineColor()
    {
        Flags &= (~Flag_UnderlineColor);
    }
    bool HasUnderlineColor() const
    {
        return (Flags & Flag_UnderlineColor) != 0;
    }
};

struct GFxTextHighlightDesc
{
    UPInt StartPos;
    UPInt Length;
    SPInt Offset;

    UPInt GlyphIndex;
    UPInt GlyphNum;

    UInt Id;
    GFxTextHighlightInfo Info;

    GFxTextHighlightDesc() : StartPos(GFC_MAX_UPINT), Length(0), Offset(-1), GlyphIndex(0), GlyphNum(0), Id(0)
    {
    }
    GFxTextHighlightDesc(SPInt startPosArg, UPInt lenArg)
        : StartPos(startPosArg), Length(lenArg), Offset(-1), GlyphIndex(0), GlyphNum(0), Id(0)
    {
    }

    bool ContainsPos(UPInt osArg) const
    {
        return (Length > 0) ? (osArg >= StartPos && osArg < StartPos + Length) : false;
    }
    bool ContainsIndex(UPInt indexArg) const
    {
        return (GlyphNum > 0) ? (indexArg >= GlyphIndex && indexArg < GlyphIndex + GlyphNum) : false;
    }
    bool IsEmpty() const
    {
        return Length == 0;
    }
};

class GFxTextHighlighterPosIterator
{
    const GFxTextHighlighter *pManager;
    UPInt CurGlyphIndex;
    UPInt NumGlyphs;
    GFxTextHighlightDesc CurDesc;

    void InitCurDesc();

  public:
    GFxTextHighlighterPosIterator()
    {
        CurGlyphIndex = NumGlyphs = 0;
    }
    GFxTextHighlighterPosIterator(const GFxTextHighlighter *pmanager, UPInt startPos, UPInt len = GFC_MAX_UPINT);

    const GFxTextHighlightDesc &operator*() const
    {
        return CurDesc;
    }
    void operator++(int);
    void operator++()
    {
        operator++(0);
    }
    void operator+=(UPInt p);

    bool IsFinished() const;
};

class GFxTextHighlighterRangeIterator
{
    const GFxTextHighlighter *pManager;
    UPInt CurTextPos;
    UPInt CurRangeIndex;
    GFxTextHighlightDesc CurDesc;
    UInt Flags;

    void InitCurDesc();

  public:
    GFxTextHighlighterRangeIterator(const GFxTextHighlighter *pmanager, UInt flags);
    GFxTextHighlighterRangeIterator(const GFxTextHighlighter *pmanager, UPInt startPos, UInt flags);

    GFxTextHighlightDesc operator*();
    void operator++(int);
    void operator++()
    {
        operator++(0);
    }

    bool IsFinished() const;
};

class GFxTextHighlighter
{
    friend class GFxTextHighlighterRangeIterator;
    friend class GFxTextHighlighterPosIterator;

  protected:
    GTL::garray<GFxTextHighlightDesc> Highlighters;
    UInt LastId;
    UPInt CorrectionPos;
    UPInt CorrectionLen;
    bool Valid;
    mutable SInt8 HasUnderline;

  public:
    GFxTextHighlighter();

    bool IsEmpty() const
    {
        return Highlighters.size() == 0;
    }

    GFxTextHighlightDesc *CreateNewHighlighter(GFxTextHighlightDesc *pdesc);

    GFxTextHighlightDesc *CreateHighlighter(const GFxTextHighlightDesc &desc);

    GFxTextHighlightDesc *CreateEmptyHighlighter(UInt *idArg)
    {
        GFxTextHighlightDesc emptyVar;
        GFxTextHighlightDesc *descVar = CreateNewHighlighter(&emptyVar);
        *idArg = emptyVar.Id;
        return descVar;
    };

    GFxTextHighlightDesc GetHighlighter(UInt id) const;
    GFxTextHighlightDesc *GetHighlighterPtr(UInt id);
    bool SetHighlighter(UInt id, const GFxTextHighlightInfo &info);
    bool FreeHighlighter(UInt id);

    GFxTextHighlighterPosIterator GetPosIterator(UPInt startPos = 0, UPInt len = GFC_MAX_UPINT) const;

    GFxTextHighlighterRangeIterator GetRangeIterator(UPInt startPos = 0, UInt flags = GFC_MAX_UINT) const;

    void UpdateGlyphIndices(const GFxTextCompositionString *pcs);

    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
    void Validate()
    {
        Valid = true;
    }
    bool IsValid() const
    {
        return Valid;
    }

    bool HasUnderlineHighlight() const;
};

#endif
