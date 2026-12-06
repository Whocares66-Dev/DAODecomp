#ifndef INC_TEXT_GFXTEXTCORE_H
#define INC_TEXT_GFXTEXTCORE_H

// #define GFC_NO_CSS_SUPPORT

#include "../GUTF8Util.h"
#include "../GTLTypes.h"
#include "../GRange.h"
#include "GFxTextLineBuffer.h"

#define MAX_FONT_NAME_LEN 50
#define GFX_ACTIVE_SEL_BKCOLOR 0xFF000000u
#define GFX_INACTIVE_SEL_BKCOLOR 0xFF808080u
#define GFX_ACTIVE_SEL_TEXTCOLOR 0xFFFFFFFFu
#define GFX_INACTIVE_SEL_TEXTCOLOR 0xFFFFFFFFu

class GFxTextParagraph;

template <typename T> SInt RoundTwips(T v)
{
    return SInt(v + 0.5) / 20 * 20;
}

template <typename T> SInt AlignTwipsToPixel(T v)
{
    return SInt(v);
}

#ifdef GFC_BUILD_DEBUG
template <class T> void _dump(GRangeDataArray<T> &ranges)
{
    printf("-----\n");
    typename GRangeDataArray<T>::Iterator it = ranges.Begin();
    for (; !it.IsFinished(); ++it)
    {
        GRangeData<T> &r = *it;
        printf("i = %d, ei = %d\n", r.Index, r.NextIndex());
    }
    printf("-----\n");
}
#endif

#include "GFxTextHTMLImageTagDesc.h"

class GFxTextFormat : public GRefCountBase<GFxTextFormat>
{

  public:
    friend class HashFunctor;
    struct HashFunctor
    {
        size_t operator()(const GFxTextFormat &data) const;
    };

  protected:
    GFxString FontList;
    GFxString Url;
    GPtr<GFxTextHTMLImageTagDesc> pImageDesc;
    GPtr<GFxFontHandle> pFontHandle;

    UInt32 Color;
    SInt16 LetterSpacing;
    UInt16 FontSize;

    enum
    {
        Format_Bold = 0x1,
        Format_Italic = 0x2,
        Format_Underline = 0x4,
        Format_Kerning = 0x8
    };
    UInt8 FormatFlags;

    enum
    {
        PresentMask_Color = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList = 4,
        PresentMask_FontSize = 8,
        PresentMask_Bold = 0x10,
        PresentMask_Italic = 0x20,
        PresentMask_Underline = 0x40,
        PresentMask_Kerning = 0x80,
        PresentMask_Url = 0x100,
        PresentMask_ImageDesc = 0x200,
        PresentMask_Alpha = 0x400,
        PresentMask_FontHandle = 0x800,
        PresentMask_SingleFontName = 0x1000
    };
    UInt16 PresentMask;

  public:
    GFxTextFormat() : Color(0xFF000000u), LetterSpacing(0), FontSize(0), FormatFlags(0), PresentMask(0)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    GFxTextFormat(const GFxTextFormat &srcfmtArg)
        : FontList(srcfmtArg.FontList), Url(srcfmtArg.Url), pImageDesc(srcfmtArg.pImageDesc),
          pFontHandle(srcfmtArg.pFontHandle), Color(srcfmtArg.Color), LetterSpacing(srcfmtArg.LetterSpacing),
          FontSize(srcfmtArg.FontSize), FormatFlags(srcfmtArg.FormatFlags), PresentMask(srcfmtArg.PresentMask)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    ~GFxTextFormat()
    {
    }

    void SetBold(bool bold = true);
    void ClearBold()
    {
        FormatFlags &= ~Format_Bold;
        PresentMask &= ~PresentMask_Bold;
    }
    bool IsBold() const
    {
        return (FormatFlags & Format_Bold) != 0;
    }

    void SetItalic(bool italic = true);
    void ClearItalic()
    {
        FormatFlags &= ~Format_Italic;
        PresentMask &= ~PresentMask_Italic;
    }
    bool IsItalic() const
    {
        return (FormatFlags & Format_Italic) != 0;
    }

    void SetUnderline(bool underline = true);
    void ClearUnderline()
    {
        FormatFlags &= ~Format_Underline;
        PresentMask &= ~PresentMask_Underline;
    }
    bool IsUnderline() const
    {
        return (FormatFlags & Format_Underline) != 0;
    }

    void SetKerning(bool kerning = true);
    void ClearKerning()
    {
        FormatFlags &= ~Format_Kerning;
        PresentMask &= ~PresentMask_Kerning;
    }
    bool IsKerning() const
    {
        return (FormatFlags & Format_Kerning) != 0;
    }

    void SetColor(const GColor &colorArg)
    {
        Color = colorArg.ToColor32();
        PresentMask |= PresentMask_Color;
    }
    GColor GetColor() const
    {
        return GColor(Color);
    }

    void SetColor32(UInt32 colorArg)
    {
        Color = (colorArg & 0xFFFFFF) | (Color & 0xFF000000u);
        PresentMask |= PresentMask_Color;
    }
    UInt32 GetColor32() const
    {
        return Color;
    }
    void ClearColor()
    {
        Color = 0xFF000000u;
        PresentMask &= ~PresentMask_Color;
    }

    void SetAlpha(UInt8 alphaArg)
    {
        Color = (Color & 0xFFFFFFu) | (UInt32(alphaArg) << 24);
        PresentMask |= PresentMask_Alpha;
    }
    UInt8 GetAlpha() const
    {
        return UInt8((Color >> 24) & 0xFF);
    }
    void ClearAlpha()
    {
        Color |= 0xFF000000u;
        PresentMask &= ~PresentMask_Alpha;
    }

    void SetLetterSpacing(Float letterSpacingArg)
    {
        GASSERT(PixelsToTwips(letterSpacingArg) >= -32768 && PixelsToTwips(letterSpacingArg) < 32768);
        LetterSpacing = (SInt16)PixelsToTwips(letterSpacingArg);
        PresentMask |= PresentMask_LetterSpacing;
    }
    Float GetLetterSpacing() const
    {
        return TwipsToPixels(Float(LetterSpacing));
    }
    void SetLetterSpacingInTwips(SInt letterSpacingArg)
    {
        GASSERT(letterSpacingArg >= -32768 && letterSpacingArg < 32768);
        LetterSpacing = (SInt16)letterSpacingArg;
        PresentMask |= PresentMask_LetterSpacing;
    }
    SInt16 GetLetterSpacingInTwips() const
    {
        return LetterSpacing;
    }
    void ClearLetterSpacing()
    {
        LetterSpacing = 0;
        PresentMask &= ~PresentMask_LetterSpacing;
    }

    void SetFontSizeInTwips(UInt fontSizeArg)
    {
        FontSize = (fontSizeArg <= 65536) ? (UInt16)fontSizeArg : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
    UInt GetFontSizeInTwips() const
    {
        return FontSize;
    }
    void SetFontSize(Float fontSizeArg)
    {
        FontSize = (fontSizeArg < TwipsToPixels(65536.0)) ? (UInt16)PixelsToTwips(fontSizeArg) : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
    Float GetFontSize(Float scaleFactorArg) const
    {
        return TwipsToPixels((Float)FontSize) * scaleFactorArg;
    }
    Float GetFontSize() const
    {
        return TwipsToPixels((Float)FontSize);
    }
    void ClearFontSize()
    {
        FontSize = 0;
        PresentMask &= ~PresentMask_FontSize;
    }

    void SetFontName(const GFxString &fontName);
    void SetFontName(const char *pfontName, UPInt fontNameSz = GFC_MAX_UPINT);
    void SetFontName(const wchar_t *pfontName, UPInt fontNameSz = GFC_MAX_UPINT);
    void SetFontList(const GFxString &fontList);
    void SetFontList(const char *pfontList, UPInt fontListSz = GFC_MAX_UPINT);
    void SetFontList(const wchar_t *pfontList, UPInt fontListSz = GFC_MAX_UPINT);
    const GFxString &GetFontList() const;
    const GFxString &GetFontName() const
    {
        return GetFontList();
    }
    void ClearFontList()
    {
        PresentMask &= ~(PresentMask_FontList | PresentMask_SingleFontName);
    }
    void ClearFontName()
    {
        ClearFontList();
    }

    void SetFontHandle(GFxFontHandle *pfontHandle);
    GFxFontHandle *GetFontHandle() const
    {
        return (IsFontHandleSet()) ? pFontHandle : NULL;
    }
    void ClearFontHandle()
    {
        pFontHandle = NULL;
        PresentMask &= ~PresentMask_FontHandle;
    }

    void SetImageDesc(GFxTextHTMLImageTagDesc *imageArg)
    {
        pImageDesc = imageArg;
        PresentMask |= PresentMask_ImageDesc;
    }
    GFxTextHTMLImageTagDesc *GetImageDesc() const
    {
        return (IsImageDescSet()) ? pImageDesc : NULL;
    }
    void ClearImageDesc()
    {
        pImageDesc = NULL;
        PresentMask &= ~PresentMask_ImageDesc;
    }

    void SetUrl(const char *purl, UPInt urlSz = GFC_MAX_UPINT);
    void SetUrl(const wchar_t *purl, UPInt urlSz = GFC_MAX_UPINT);
    void SetUrl(const GFxString &url);
    const GFxString &GetUrl() const
    {
        return Url;
    }
    const char *GetUrlCStr() const
    {
        return (IsUrlSet()) ? Url.ToCStr() : "";
    }
    void ClearUrl()
    {
        Url.Resize(0);
        PresentMask &= ~PresentMask_Url;
    }

    bool IsBoldSet() const
    {
        return (PresentMask & PresentMask_Bold) != 0;
    }
    bool IsItalicSet() const
    {
        return (PresentMask & PresentMask_Italic) != 0;
    }
    bool IsUnderlineSet() const
    {
        return (PresentMask & PresentMask_Underline) != 0;
    }
    bool IsKerningSet() const
    {
        return (PresentMask & PresentMask_Kerning) != 0;
    }
    bool IsFontSizeSet() const
    {
        return (PresentMask & PresentMask_FontSize) != 0;
    }
    bool IsFontListSet() const
    {
        return (PresentMask & PresentMask_FontList) != 0;
    }
    bool IsFontNameSet() const
    {
        return IsFontListSet();
    }
    bool IsSingleFontNameSet() const
    {
        return (PresentMask & PresentMask_SingleFontName) != 0;
    }
    bool IsFontHandleSet() const
    {
        return (PresentMask & PresentMask_FontHandle) != 0;
    }
    bool IsImageDescSet() const
    {
        return (PresentMask & PresentMask_ImageDesc) != 0;
    }
    bool IsColorSet() const
    {
        return (PresentMask & PresentMask_Color) != 0;
    }
    bool IsAlphaSet() const
    {
        return (PresentMask & PresentMask_Alpha) != 0;
    }
    bool IsLetterSpacingSet() const
    {
        return (PresentMask & PresentMask_LetterSpacing) != 0;
    }
    bool IsUrlSet() const
    {
        return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0;
    }
    bool IsUrlCleared() const
    {
        return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() == 0;
    }

    GFxTextFormat Merge(const GFxTextFormat &fmt) const;
    GFxTextFormat Intersection(const GFxTextFormat &fmt) const;

    bool operator==(const GFxTextFormat &fArg) const
    {
        return (
            PresentMask == fArg.PresentMask && FormatFlags == fArg.FormatFlags && Color == fArg.Color &&
            FontSize == fArg.FontSize &&
            (IsFontListSet() == fArg.IsFontListSet() &&
             (!IsFontListSet() || FontList.CompareNoCase(fArg.FontList) == 0)) &&
            LetterSpacing == fArg.LetterSpacing &&
            (IsFontHandleSet() == fArg.IsFontHandleSet() &&
             (!IsFontHandleSet() || pFontHandle == fArg.pFontHandle ||
              (pFontHandle && fArg.pFontHandle && *pFontHandle == *fArg.pFontHandle))) &&
            (IsUrlSet() == fArg.IsUrlSet() && (!IsUrlSet() || Url.CompareNoCase(fArg.Url) == 0)) &&
            ((pImageDesc && fArg.pImageDesc && *pImageDesc == *fArg.pImageDesc) || (pImageDesc == fArg.pImageDesc)));
    }

    bool IsFontSame(const GFxTextFormat &fmt) const;
    void InitByDefaultValues();
};

template <class T> class GFxTextFormatPtrWrapper
{
  public:
    GPtr<T> pFormat;

    GFxTextFormatPtrWrapper()
    {
    }
    GFxTextFormatPtrWrapper(GPtr<T> &ptr) : pFormat(ptr)
    {
    }
    GFxTextFormatPtrWrapper(const GPtr<T> &ptr) : pFormat(ptr)
    {
    }
    GFxTextFormatPtrWrapper(T *ptr) : pFormat(ptr)
    {
    }
    GFxTextFormatPtrWrapper(const T *ptr) : pFormat(const_cast<T *>(ptr))
    {
    }
    GFxTextFormatPtrWrapper(T &ptr) : pFormat(ptr)
    {
    }
    GFxTextFormatPtrWrapper(const GFxTextFormatPtrWrapper &orig) : pFormat(orig.pFormat)
    {
    }

    GPtr<T> &operator*()
    {
        return pFormat;
    }
    const GPtr<T> &operator*() const
    {
        return pFormat;
    }

    operator GFxTextFormat *()
    {
        return pFormat;
    }
    operator const GFxTextFormat *() const
    {
        return pFormat;
    }

    T *operator->()
    {
        return pFormat;
    }
    const T *operator->() const
    {
        return pFormat;
    }

    T *GetPtr()
    {
        return pFormat;
    }
    const T *GetPtr() const
    {
        return pFormat;
    }

    GFxTextFormatPtrWrapper<T> &operator=(const GFxTextFormatPtrWrapper<T> &p)
    {
        pFormat = (*p).GetPtr();
        return *this;
    }
    bool operator==(const GFxTextFormatPtrWrapper<T> &p) const
    {
        return *pFormat == *p.pFormat;
    }
    bool operator==(const T *p) const
    {
        return *pFormat == *p;
    }
    bool operator==(const GPtr<T> p) const
    {
        return *pFormat == *p;
    }

    struct HashFunctor
    {
        size_t operator()(const GFxTextFormatPtrWrapper<T> &data) const
        {
            typename T::HashFunctor h;
            return h.operator()(*data.pFormat);
        }
    };
};

typedef GFxTextFormatPtrWrapper<GFxTextFormat> GFxTextFormatPtr;

class GFxTextParagraphFormat : public GRefCountBase<GFxTextParagraphFormat>
{
  public:
    friend class HashFunctor;
    struct HashFunctor
    {
        size_t operator()(const GFxTextParagraphFormat &data) const;
    };

  public:
    enum AlignType
    {
        Align_Left = 0,
        Align_Right = 1,
        Align_Justify = 2,
        Align_Center = 3
    };
    enum DisplayType
    {
        Display_Inline = 0,
        Display_Block = 1,
        Display_None = 2
    };

  protected:
    UInt *pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    AlignType Align;
    DisplayType Display;
    bool Bullet;
    enum
    {
        PresentMask_Alignment = 0x01,
        PresentMask_BlockIndent = 0x02,
        PresentMask_Indent = 0x04,
        PresentMask_Leading = 0x08,
        PresentMask_LeftMargin = 0x10,
        PresentMask_RightMargin = 0x20,
        PresentMask_TabStops = 0x40,
        PresentMask_Bullet = 0x80,
        PresentMask_Display = 0x100
    };
    UInt16 PresentMask;

  public:
    GFxTextParagraphFormat()
        : pTabStops(NULL), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0), RightMargin(0), Align(Align_Left),
          Display(Display_Inline), Bullet(0), PresentMask(0)
    {
    }

    GFxTextParagraphFormat(const GFxTextParagraphFormat &srcArg)
        : pTabStops(NULL), BlockIndent(srcArg.BlockIndent), Indent(srcArg.Indent), Leading(srcArg.Leading),
          LeftMargin(srcArg.LeftMargin), RightMargin(srcArg.RightMargin), Align(srcArg.Align), Display(srcArg.Display),
          Bullet(srcArg.Bullet), PresentMask(srcArg.PresentMask)
    {
        SetTabStopsArray(srcArg.pTabStops);
    }
    ~GFxTextParagraphFormat()
    {
        FreeTabStops();
    }

    void SetAlignment(AlignType alignArg)
    {
        Align = alignArg;
        PresentMask |= PresentMask_Alignment;
    }
    void ClearAlignment()
    {
        Align = Align_Left;
        PresentMask &= ~PresentMask_Alignment;
    }
    bool IsAlignmentSet() const
    {
        return (PresentMask & PresentMask_Alignment) != 0;
    }
    bool IsLeftAlignment() const
    {
        return IsAlignmentSet() && Align == Align_Left;
    }
    bool IsRightAlignment() const
    {
        return IsAlignmentSet() && Align == Align_Right;
    }
    bool IsCenterAlignment() const
    {
        return IsAlignmentSet() && Align == Align_Center;
    }
    bool IsJustifyAlignment() const
    {
        return IsAlignmentSet() && Align == Align_Justify;
    }
    AlignType GetAlignment() const
    {
        return Align;
    }

    void SetBullet(bool bulletArg = true)
    {
        Bullet = bulletArg;
        PresentMask |= PresentMask_Bullet;
    }
    void ClearBullet()
    {
        Bullet = false;
        PresentMask &= ~PresentMask_Bullet;
    }
    bool IsBulletSet() const
    {
        return (PresentMask & PresentMask_Bullet) != 0;
    }
    bool IsBullet() const
    {
        return IsBulletSet() && Bullet;
    }

    void SetBlockIndent(UInt valueArg)
    {
        GASSERT(valueArg < 65536);
        BlockIndent = (UInt16)valueArg;
        PresentMask |= PresentMask_BlockIndent;
    }
    UInt GetBlockIndent() const
    {
        return BlockIndent;
    }
    void ClearBlockIndent()
    {
        BlockIndent = 0;
        PresentMask &= ~PresentMask_BlockIndent;
    }
    bool IsBlockIndentSet() const
    {
        return (PresentMask & PresentMask_BlockIndent) != 0;
    }

    void SetIndent(SInt valueArg)
    {
        GASSERT(valueArg >= -32768 && valueArg < 32768);
        Indent = (SInt16)valueArg;
        PresentMask |= PresentMask_Indent;
    }
    SInt GetIndent() const
    {
        return Indent;
    }
    void ClearIndent()
    {
        Indent = 0;
        PresentMask &= ~PresentMask_Indent;
    }
    bool IsIndentSet() const
    {
        return (PresentMask & PresentMask_Indent) != 0;
    }

    void SetLeading(SInt valueArg)
    {
        GASSERT(valueArg >= -32768 && valueArg < 32768);
        Leading = (SInt16)valueArg;
        PresentMask |= PresentMask_Leading;
    }
    SInt GetLeading() const
    {
        return Leading;
    }
    void ClearLeading()
    {
        Leading = 0;
        PresentMask &= ~PresentMask_Leading;
    }
    bool IsLeadingSet() const
    {
        return (PresentMask & PresentMask_Leading) != 0;
    }

    void SetLeftMargin(UInt valueArg)
    {
        GASSERT(valueArg < 65536);
        LeftMargin = (UInt16)valueArg;
        PresentMask |= PresentMask_LeftMargin;
    }
    UInt GetLeftMargin() const
    {
        return LeftMargin;
    }
    void ClearLeftMargin()
    {
        LeftMargin = 0;
        PresentMask &= ~PresentMask_LeftMargin;
    }
    bool IsLeftMarginSet() const
    {
        return (PresentMask & PresentMask_LeftMargin) != 0;
    }

    void SetRightMargin(UInt valueArg)
    {
        GASSERT(valueArg < 65536);
        RightMargin = (UInt16)valueArg;
        PresentMask |= PresentMask_RightMargin;
    }
    UInt GetRightMargin() const
    {
        return RightMargin;
    }
    void ClearRightMargin()
    {
        RightMargin = 0;
        PresentMask &= ~PresentMask_RightMargin;
    }
    bool IsRightMarginSet() const
    {
        return (PresentMask & PresentMask_RightMargin) != 0;
    }

    void SetTabStops(UInt num, ...);
    const UInt *GetTabStops(UInt *pnum) const;
    void SetTabStops(const UInt *psrcTabStops);
    const UInt *GetTabStops() const
    {
        return pTabStops;
    }
    void SetTabStopsNum(UInt numArg)
    {
        AllocTabStops(numArg);
        PresentMask |= PresentMask_TabStops;
    }
    void SetTabStopsElement(UInt idx, UInt val);
    void ClearTabStops()
    {
        FreeTabStops();
        PresentMask &= ~PresentMask_TabStops;
    }
    bool IsTabStopsSet() const
    {
        return (PresentMask & PresentMask_TabStops) != 0;
    }

    void SetDisplay(DisplayType displayArg)
    {
        Display = displayArg;
        PresentMask |= PresentMask_Display;
    }
    void ClearDisplay()
    {
        Display = Display_Inline;
        PresentMask &= ~PresentMask_Display;
    }
    bool IsDisplaySet() const
    {
        return (PresentMask & PresentMask_Display) != 0;
    }
    DisplayType GetDisplay() const
    {
        return Display;
    }

    GFxTextParagraphFormat Merge(const GFxTextParagraphFormat &fmt) const;
    GFxTextParagraphFormat Intersection(const GFxTextParagraphFormat &fmt) const;

    GFxTextParagraphFormat &operator=(const GFxTextParagraphFormat &src);

    bool operator==(const GFxTextParagraphFormat &fArg) const
    {
        return (PresentMask == fArg.PresentMask && BlockIndent == fArg.BlockIndent && Indent == fArg.Indent &&
                Leading == fArg.Leading && LeftMargin == fArg.LeftMargin && RightMargin == fArg.RightMargin &&
                TabStopsEqual(fArg.pTabStops) && Align == fArg.Align && Bullet == fArg.Bullet &&
                Display == fArg.Display);
    }

    void InitByDefaultValues();

  protected:
    void AllocTabStops(UInt num);
    void FreeTabStops();
    bool TabStopsEqual(const UInt *psrcTabStops) const;
    void SetTabStopsArray(const UInt *psrcTabStops);
};

typedef GFxTextFormatPtrWrapper<GFxTextParagraphFormat> GFxTextParagraphFormatPtr;

class GFxTextAllocator : public GRefCountBase<GFxTextAllocator>
{
    typedef GTL::ghash_set<GFxTextFormatPtr, GFxTextFormatPtr::HashFunctor> TextFormatStorageType;
    typedef GTL::ghash_set<GFxTextParagraphFormatPtr, GFxTextParagraphFormatPtr::HashFunctor>
        ParagraphFormatStorageType;

    TextFormatStorageType TextFormatStorage;
    ParagraphFormatStorageType ParagraphFormatStorage;
    UInt32 NewParagraphId;

  public:
    GFxTextAllocator() : NewParagraphId(1)
    {
    }
    ~GFxTextAllocator()
    {
        GASSERT(1);
    }

    wchar_t *AllocText(UPInt numCharArg)
    {
        return (wchar_t *)GALLOC(numCharArg * sizeof(wchar_t));
    }
    wchar_t *ReallocText(wchar_t *strArg, UPInt oldLengthArg, UPInt newLengthArg)
    {
        GUNUSED(oldLengthArg);
        return (wchar_t *)GREALLOC(strArg, newLengthArg * sizeof(wchar_t));
    }
    void FreeText(wchar_t *strArg)
    {
        GFREE(strArg);
    }
    void *AllocRaw(UPInt numBytesArg)
    {
        return GALLOC(numBytesArg);
    }
    void FreeRaw(void *strArg)
    {
        GFREE(strArg);
    }

    GFxTextFormat *AllocateTextFormat(const GFxTextFormat &srcfmtArg)
    {
        GFxTextFormatPtr *pfmtVar = TextFormatStorage.get(&srcfmtArg);
        if (pfmtVar)
        {
            pfmtVar->GetPtr()->AddRef();
            return pfmtVar->GetPtr();
        }
        GFxTextFormat *fmtVar = new GFxTextFormat(srcfmtArg);
        TextFormatStorage.set(fmtVar);
        return fmtVar;
    }

    GFxTextParagraphFormat *AllocateParagraphFormat(const GFxTextParagraphFormat &srcfmtArg)
    {
        GFxTextParagraphFormatPtr *pfmtVar = ParagraphFormatStorage.get(&srcfmtArg);
        if (pfmtVar)
        {
            pfmtVar->GetPtr()->AddRef();
            return pfmtVar->GetPtr();
        }
        GFxTextParagraphFormat *fmtVar = new GFxTextParagraphFormat(srcfmtArg);
        ParagraphFormatStorage.set(fmtVar);
        return fmtVar;
    }

    GFxTextParagraph *AllocateParagraph();
    GFxTextParagraph *AllocateParagraph(const GFxTextParagraph &srcPara);

    UInt32 AllocateParagraphId()
    {
        return NewParagraphId++;
    }
    UInt32 GetNextParagraphId()
    {
        return NewParagraphId;
    }
};

template <typename T> struct CachedPrimValue
{
    mutable T Value;
    mutable UInt16 FormatCounter;

    CachedPrimValue() : FormatCounter(0)
    {
    }
    CachedPrimValue(T v) : Value(v), FormatCounter(0)
    {
    }
    CachedPrimValue(T v, UInt16 counter) : Value(v), FormatCounter(counter)
    {
    }

    void SetValue(T v, UInt16 counter)
    {
        Value = v;
        FormatCounter = counter;
    }
    operator T() const
    {
        return Value;
    }
    bool IsValid(UInt16 fmtCnt)
    {
        return FormatCounter == fmtCnt;
    }
};

template <typename T> struct CachedValue
{
    mutable T Value;
    mutable UInt16 FormatCounter;

    CachedValue() : FormatCounter(0)
    {
    }
    CachedValue(const T &v) : Value(v), FormatCounter(0)
    {
    }
    CachedValue(const T &v, UInt16 counter) : Value(v), FormatCounter(counter)
    {
    }

    void SetValue(const T &v, UInt16 counter)
    {
        Value = v;
        FormatCounter = counter;
    }
    T &GetValue() const
    {
        return Value;
    }
    T &operator*() const
    {
        return Value;
    }
    T *operator->() const
    {
        return &Value;
    }

    bool IsValid(UInt16 fmtCnt)
    {
        return FormatCounter == fmtCnt;
    }
    void Invalidate()
    {
        --FormatCounter;
    }
};

#endif
