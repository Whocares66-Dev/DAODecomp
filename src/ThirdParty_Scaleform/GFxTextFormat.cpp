// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextCore.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline UInt HashFormatWords(const UInt (&words)[4], UInt size)
{
    const UByte *bytes = reinterpret_cast<const UByte *>(words);
    UInt hash = 5381;
    do
    {
        --size;
        hash = hash * 0x1003f + bytes[size];
    } while (size > 0);
    return hash;
}

// FUNCTION: 0x009A01D0
void GFxTextFormat::SetUrl(const char *url, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_strlen(url);
    Url.Resize(0);
    Url.AppendString(url, length);
    PresentMask |= PresentMask_Url;
}

// FUNCTION: 0x009A0220
void GFxTextFormat::SetUrl(const wchar_t *url, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_wcslen(url);
    Url.Resize(0);
    Url.AppendString(url, length);
    PresentMask |= PresentMask_Url;
}

// FUNCTION: 0x009A0260
void GFxTextFormat::SetUrl(const GFxString &url)
{
    Url = url;
    PresentMask |= PresentMask_Url;
}

// FUNCTION: 0x009A0280
void GFxTextFormat::SetUnderline(bool enabled)
{
    if (enabled)
        FormatFlags |= Format_Underline;
    else
        FormatFlags &= ~Format_Underline;
    PresentMask |= PresentMask_Underline;
}

// FUNCTION: 0x009A02A0
void GFxTextFormat::SetKerning(bool enabled)
{
    if (enabled)
        FormatFlags |= Format_Kerning;
    else
        FormatFlags &= ~Format_Kerning;
    PresentMask |= PresentMask_Kerning;
}

// FUNCTION: 0x00985CC0 GFxTextParagraphFormat::GFxTextParagraphFormat

// FUNCTION: 0x009A02D0
const unsigned *GFxTextParagraphFormat::GetTabStops(unsigned *count) const
{
    if (pTabStops)
    {
        if (count)
            *count = *pTabStops;
        return pTabStops + 1;
    }
    return 0;
}

// FUNCTION: 0x009A0300
void GFxTextParagraphFormat::SetTabStopsElement(unsigned index, unsigned value)
{
    unsigned *stops = pTabStops;
    if (stops && index < stops[0])
        stops[index + 1] = value;
}

// FUNCTION: 0x009A0320
void GFxTextParagraphFormat::FreeTabStops()
{
    GMemory::Free(pTabStops);
    pTabStops = 0;
}

// FUNCTION: 0x009A0340
bool GFxTextParagraphFormat::TabStopsEqual(const UInt *other) const
{
    const UInt *stops = pTabStops;
    if (stops == other)
        return true;
    if (!stops || !other || stops[0] != other[0])
        return false;
    return memcmp(stops + 1, other + 1, stops[0] * sizeof(UInt)) == 0;
}

// FUNCTION: 0x009A0420
size_t GFxTextHTMLImageTagDesc::GetHash() const
{
    UInt words[4] = {VSpace, HSpace, ParaId, Alignment};
    UInt hash = HashFormatWords(words, sizeof(words));
    hash ^= GFxString::BernsteinHashFunctionCIS(Url.ToCStr(), Url.GetSize());
    return GFxString::BernsteinHashFunctionCIS(Id.ToCStr(), Id.GetSize()) ^ hash;
}

// FUNCTION: 0x009A04B0
bool GFxTextFormat::IsFontSame(const GFxTextFormat &fmt) const
{
    bool sameFont = IsFontListSet() && fmt.IsFontListSet() && FontList.CompareNoCase(fmt.FontList.ToCStr()) == 0;
    if (!sameFont)
        sameFont = IsFontHandleSet() && fmt.IsFontHandleSet() && pFontHandle == fmt.pFontHandle;
    return sameFont && IsBold() == fmt.IsBold() && IsItalic() == fmt.IsItalic();
}

// FUNCTION: 0x009A0530
size_t GFxTextFormat::HashFunctor::operator()(const GFxTextFormat &format) const
{
    UInt words[4];
    words[1] = 0;
    words[0] = 0;
    words[2] = 0;
    words[3] = 0;
    if ((static_cast<UByte>(format.PresentMask) & 1) ||
        (static_cast<UByte>(static_cast<UInt16>(format.PresentMask >> 10)) & 1))
        words[0] = format.Color;
    if (static_cast<UByte>(format.PresentMask >> 1) & 1)
        words[1] = format.LetterSpacing;
    if (static_cast<UByte>(format.PresentMask >> 3) & 1)
        words[1] |= static_cast<UInt>(format.FontSize) << 16;
    words[0] |= static_cast<UInt>(format.FormatFlags) << 24;
    words[1] |= static_cast<UInt>(format.PresentMask) << 24;
    if (format.pFontHandle)
        words[2] = 1;
    if ((static_cast<UByte>(format.PresentMask >> 9) & 1) && format.pImageDesc)
        words[3] = format.pImageDesc->GetHash();

    UInt hash = HashFormatWords(words, sizeof(words));
    if (static_cast<UByte>(format.PresentMask >> 2) & 1)
        hash ^= GFxString::BernsteinHashFunctionCIS(format.FontList.ToCStr(), format.FontList.GetSize());
    if ((format.PresentMask & PresentMask_Url) && format.Url.GetLength())
        hash ^= GFxString::BernsteinHashFunctionCIS(format.Url.ToCStr(), format.Url.GetSize());
    return hash;
}

// FUNCTION: 0x009A0650
void GFxTextParagraphFormat::InitByDefaultValues()
{
    Align = Align_Left;
    BlockIndent = 0;
    Bullet = false;
    Indent = 0;
    Leading = 0;
    LeftMargin = 0;
    RightMargin = 0;
    PresentMask = (UInt16)((PresentMask & ~(PresentMask_BlockIndent | PresentMask_Indent | PresentMask_Leading |
                                            PresentMask_LeftMargin | PresentMask_RightMargin | PresentMask_Bullet)) |
                           PresentMask_Alignment);
    FreeTabStops();
    PresentMask &= ~PresentMask_TabStops;
}

// FUNCTION: 0x009A0690
void GFxTextParagraphFormat::AllocTabStops(UInt num)
{
    FreeTabStops();
    pTabStops = (UInt *)GALLOC((num + 1) * sizeof(UInt));
    pTabStops[0] = num;
}

// FUNCTION: 0x009A06C0
void GFxTextParagraphFormat::CopyTabStops(const UInt *psrcTabStops)
{
    if (psrcTabStops)
    {
        UInt count = psrcTabStops[0];
        if (!pTabStops || pTabStops[0] != count)
            AllocTabStops(count);
        memcpy(pTabStops + 1, psrcTabStops + 1, count * sizeof(UInt));
        return;
    }
    FreeTabStops();
}

// FUNCTION: 0x009A0710
GFxTextParagraphFormat &GFxTextParagraphFormat::operator=(const GFxTextParagraphFormat &other)
{
    BlockIndent = other.BlockIndent;
    Indent = other.Indent;
    Leading = other.Leading;
    LeftMargin = other.LeftMargin;
    RightMargin = other.RightMargin;
    Align = other.Align;
    Bullet = other.Bullet;
    Display = other.Display;
    PresentMask = other.PresentMask;
    CopyTabStops(other.pTabStops);
    return *this;
}

// FUNCTION: 0x009A0770
size_t GFxTextParagraphFormat::HashFunctor::operator()(const GFxTextParagraphFormat &fmt) const
{
    size_t h = 0;
    if (fmt.IsTabStopsSet() && fmt.pTabStops)
        h ^= GTL::gfixed_size_hash<UInt>::sdbm_hash(fmt.pTabStops, (fmt.pTabStops[0] + 1) * sizeof(UInt));
    if (fmt.IsBlockIndentSet())
        h ^= fmt.BlockIndent;
    if (fmt.IsIndentSet())
        h ^= (size_t)fmt.Indent << 8;
    if (fmt.IsLeadingSet())
        h ^= (size_t)fmt.Leading << 12;
    if (fmt.IsLeftMarginSet())
        h ^= (size_t)fmt.LeftMargin << 16;
    if (fmt.IsRightMarginSet())
        h ^= (size_t)fmt.RightMargin << 18;
    size_t bits = ((((size_t)fmt.PresentMask << 8) | (size_t)fmt.GetAlignment()) << 1) | (size_t)fmt.IsBullet();
    return bits ^ ((size_t)fmt.Display << 10) ^ h;
}

static __forceinline int CompareFontNames(const GFxString &current, const GFxString &incoming)
{
    const char *incomingName = incoming.ToCStr();
    const char *currentName = current.ToCStr();
    return GFxString::CompareNoCase(currentName, incomingName);
}

// FUNCTION: 0x009A0850
const GFxString &GFxTextFormat::GetFontList() const
{
    static GFxString empty;
    if (IsFontListSet())
        return FontList;
    return empty;
}

// FUNCTION: 0x009A0890
void GFxTextParagraphFormat::SetTabStops(const UInt *psrcTabStops)
{
    if (psrcTabStops && psrcTabStops[0] > 0)
    {
        CopyTabStops(psrcTabStops);
        PresentMask |= PresentMask_TabStops;
    }
    else
    {
        FreeTabStops();
        PresentMask &= ~PresentMask_TabStops;
    }
}

// FUNCTION: 0x009A08C0
GFxTextParagraphFormat GFxTextParagraphFormat::Merge(const GFxTextParagraphFormat &fmt) const
{
    GFxTextParagraphFormat result(*this);
    if (fmt.IsAlignmentSet())
        result.SetAlignment(fmt.GetAlignment());
    if (fmt.IsBulletSet())
        result.SetBullet(fmt.IsBullet());
    if (fmt.IsBlockIndentSet())
        result.SetBlockIndent(fmt.GetBlockIndent());
    if (fmt.IsIndentSet())
        result.SetIndent(fmt.GetIndent());
    if (fmt.IsLeadingSet())
        result.SetLeading(fmt.GetLeading());
    if (fmt.IsLeftMarginSet())
        result.SetLeftMargin(fmt.GetLeftMargin());
    if (fmt.IsRightMarginSet())
        result.SetRightMargin(fmt.GetRightMargin());
    if (fmt.IsTabStopsSet())
        result.SetTabStops(fmt.GetTabStops());
    if (fmt.IsDisplaySet())
        result.SetDisplay(fmt.GetDisplay());
    return result;
}

// FUNCTION: 0x009A09B0
GFxTextParagraphFormat GFxTextParagraphFormat::Intersection(const GFxTextParagraphFormat &other) const
{
    GFxTextParagraphFormat result;
    if (IsAlignmentSet() && other.IsAlignmentSet() && GetAlignment() == other.GetAlignment())
        result.SetAlignment(other.GetAlignment());
    if (IsBulletSet() && other.IsBulletSet() && IsBullet() == other.IsBullet())
        result.SetBullet(other.IsBullet());
    if (IsBlockIndentSet() && other.IsBlockIndentSet() && GetBlockIndent() == other.GetBlockIndent())
        result.SetBlockIndent(other.GetBlockIndent());
    if (IsIndentSet() && other.IsIndentSet() && GetIndent() == other.GetIndent())
        result.SetIndent(other.GetIndent());
    if (IsLeadingSet() && other.IsLeadingSet() && GetLeading() == other.GetLeading())
        result.SetLeading(other.GetLeading());
    if (IsLeftMarginSet() && other.IsLeftMarginSet() && GetLeftMargin() == other.GetLeftMargin())
        result.SetLeftMargin(other.GetLeftMargin());
    if (IsRightMarginSet() && other.IsRightMarginSet() && GetRightMargin() == other.GetRightMargin())
        result.SetRightMargin(other.GetRightMargin());
    if (IsTabStopsSet() && other.IsTabStopsSet() && TabStopsEqual(other.pTabStops))
        result.SetTabStops(other.pTabStops);
    if (IsDisplaySet() && other.IsDisplaySet() && GetDisplay() == other.GetDisplay())
        result.SetDisplay(other.GetDisplay());
    return result;
}

// FUNCTION: 0x009A0B80
void GFxTextFormat::SetFontList(const GFxString &fonts)
{
    if (IsFontHandleSet() && (FontList.GetLength() != fonts.GetLength() || CompareFontNames(FontList, fonts)))
    {
        pFontHandle = NULL;
        _ReadWriteBarrier();
        PresentMask &= ~PresentMask_FontHandle;
    }
    FontList = fonts;
    PresentMask |= PresentMask_FontList;
    if (strchr(FontList.ToCStr(), ',') == 0)
        PresentMask |= PresentMask_SingleFontName;
    else
        PresentMask &= ~PresentMask_SingleFontName;
}

// FUNCTION: 0x009A0C20
void GFxTextFormat::SetFontList(const char *fonts, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_strlen(fonts);
    if (IsFontHandleSet())
    {
        if (FontList.GetLength() != length || GFxString::CompareNoCase(FontList.ToCStr(), fonts, length))
            ClearFontHandle();
    }
    FontList.Resize(0);
    FontList.AppendString(fonts, length);
    PresentMask |= PresentMask_FontList;
    if (strchr(FontList.ToCStr(), ',') == 0)
        PresentMask |= PresentMask_SingleFontName;
    else
        PresentMask &= ~PresentMask_SingleFontName;
}

// FUNCTION:0x009A0CE0
void GFxTextFormat::SetFontList(const wchar_t *pfontList, UPInt fontListSz)
{
    if (fontListSz == GFC_MAX_UPINT)
        fontListSz = gfc_wcslen(pfontList);

    if (IsFontHandleSet())
    {
        if (FontList.GetLength() == fontListSz)
        {
            for (UPInt i = 0; i < fontListSz; ++i)
            {
                if (gfc_towlower((wchar_t)FontList[i]) != gfc_towlower(pfontList[i]))
                {
                    ClearFontHandle();
                    break;
                }
            }
        }
        else
            ClearFontHandle();
    }
    FontList.Resize(0);
    FontList.AppendString(pfontList, fontListSz);
    PresentMask |= PresentMask_FontList;
    if (strchr(FontList.ToCStr(), ',') == NULL)
        PresentMask |= PresentMask_SingleFontName;
    else
        PresentMask &= ~PresentMask_SingleFontName;
}

// FUNCTION: 0x009A0DC0
void GFxTextFormat::SetFontName(const char *text, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_strlen(text);
    SetFontList(text, length);
}

// FUNCTION: 0x009A0DF0
void GFxTextFormat::SetFontHandle(GFxFontHandle *fontHandle)
{
    pFontHandle = fontHandle;
    _ReadWriteBarrier();
    PresentMask |= PresentMask_FontHandle;
}

// FUNCTION: 0x009A0E20
void GFxTextFormat::SetBold(bool enabled)
{
    if (IsFontHandleSet() && IsBold() != enabled)
        ClearFontHandle();
    if (enabled)
        FormatFlags |= Format_Bold;
    else
        FormatFlags &= ~Format_Bold;
    PresentMask |= PresentMask_Bold;
}

// FUNCTION: 0x009A0E80
void GFxTextFormat::SetItalic(bool enabled)
{
    if (IsFontHandleSet() && IsItalic() != enabled)
        ClearFontHandle();
    if (enabled)
        FormatFlags |= Format_Italic;
    else
        FormatFlags &= ~Format_Italic;
    PresentMask |= PresentMask_Italic;
}

// FUNCTION: 0x009A0EE0
GFxTextFormat GFxTextFormat::Merge(const GFxTextFormat &other) const
{
    // VC8 initializes this stack slot before constructing the return value.
    volatile int returnState = 0;
    GFxTextFormat result(*this);
    if (other.IsBoldSet())
        result.SetBold(other.IsBold());
    if (other.IsItalicSet())
        result.SetItalic(other.IsItalic());
    if (other.IsUnderlineSet())
        result.SetUnderline(other.IsUnderline());
    if (other.IsKerningSet())
        result.SetKerning(other.IsKerning());
    if (other.IsColorSet())
        result.SetColor(other.GetColor());
    if (other.IsAlphaSet())
        result.SetAlpha(other.GetAlpha());
    if (other.IsLetterSpacingSet())
        result.SetLetterSpacingInTwips(other.GetLetterSpacingInTwips());
    if (other.IsFontSizeSet())
        result.SetFontSizeInTwips(other.GetFontSizeInTwips());
    if (other.IsFontListSet())
        result.SetFontList(other.GetFontList());
    if (other.IsFontHandleSet())
        result.SetFontHandle(other.pFontHandle);
    if (other.IsUrlCleared())
        result.ClearUrl();
    else if (other.IsUrlSet())
        result.SetUrl(other.Url);
    if (other.IsImageDescSet())
        result.SetImageDesc(other.pImageDesc);
    return result;
}

// FUNCTION: 0x009A10A0
GFxTextFormat GFxTextFormat::Intersection(const GFxTextFormat &other) const
{
    GFxTextFormat result;
    if (IsBoldSet() && other.IsBoldSet() && IsBold() == other.IsBold())
        result.SetBold(other.IsBold());
    if (IsItalicSet() && other.IsItalicSet() && IsItalic() == other.IsItalic())
        result.SetItalic(other.IsItalic());
    if (IsUnderlineSet() && other.IsUnderlineSet() && IsUnderline() == other.IsUnderline())
        result.SetUnderline(other.IsUnderline());
    if (IsKerningSet() && other.IsKerningSet() && IsKerning() == other.IsKerning())
        result.SetKerning(other.IsKerning());
    if (IsColorSet() && other.IsColorSet() && Color == other.Color)
        result.SetColor(other.GetColor());
    if (IsAlphaSet() && other.IsAlphaSet() && GetAlpha() == other.GetAlpha())
        result.SetAlpha(other.GetAlpha());
    if (IsLetterSpacingSet() && other.IsLetterSpacingSet() && GetLetterSpacing() == other.GetLetterSpacing())
        result.SetLetterSpacingInTwips(other.GetLetterSpacingInTwips());
    if (IsFontSizeSet() && other.IsFontSizeSet() && FontSize == other.FontSize)
        result.SetFontSizeInTwips(other.GetFontSizeInTwips());
    if (IsFontListSet() && other.IsFontListSet() && FontList.CompareNoCase(other.FontList) == 0)
        result.SetFontList(other.GetFontList());
    if (IsFontHandleSet() && other.IsFontHandleSet() && GetFontHandle() == other.GetFontHandle())
        result.SetFontHandle(other.GetFontHandle());
    if (IsUrlSet() && other.IsUrlSet() && Url.CompareNoCase(other.Url) == 0)
        result.SetUrl(other.Url);
    if (IsImageDescSet() && other.IsImageDescSet() && GetImageDesc() == other.GetImageDesc())
        result.SetImageDesc(other.GetImageDesc());
    return result;
}

// FUNCTION: 0x00AD9120 `GFxTextFormat::GetFontList'::`2'::`dynamic atexit destructor for 'empty''

// FUNCTION: 0x009A13C0
void GFxTextFormat::InitByDefaultValues()
{
    SetColor32(0);
    SetFontList("Times New Roman");
    SetFontSize(12.0f);
    SetBold(false);
    SetItalic(false);
    SetUnderline(false);
    SetKerning(false);
    ClearAlpha();
    ClearLetterSpacing();
    ClearUrl();
}
