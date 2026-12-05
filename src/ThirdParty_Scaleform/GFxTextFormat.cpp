// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <new>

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

// FUNCTION: 0x009255F0 GFxTextFormat::GFxTextFormat

// FUNCTION: 0x00925640 GFxTextFormat::~GFxTextFormat

#pragma inline_depth(0)
void ConstructGFxTextFormat(void *storage)
{
    ::new (storage) GFxTextFormat;
}

GFxTextFormat &AssignGFxTextFormat(GFxTextFormat &format, const GFxTextFormat &other)
{
    return format.operator=(other);
}

#pragma inline_depth()
// FUNCTION: 0x00925AC0 GFxTextFormat::operator=

// FUNCTION: 0x00984E60 GFxTextFormat::SetAlpha

// FUNCTION: 0x00985A50 GFxTextFormat::SetLetterSpacing
void (GFxTextFormat::*EmitTextLetterSpacing())(Float)
{
    return &GFxTextFormat::SetLetterSpacing;
}

// FUNCTION: 0x00985A80 GFxTextFormat::SetFontSize
void (GFxTextFormat::*EmitTextFontSize())(Float)
{
    return &GFxTextFormat::SetFontSize;
}

#pragma inline_depth(0)
void SetTextFormatAlpha(GFxTextFormat &format, UInt8 alpha)
{
    format.GFxTextFormat::SetAlpha(alpha);
}

#pragma inline_depth()
// FUNCTION: 0x00985B10 GFxTextFormat::SetImageDesc
void (GFxTextFormat::*EmitTextImageDesc())(GFxTextHTMLImageTagDesc *)
{
    return &GFxTextFormat::SetImageDesc;
}

// FUNCTION: 0x00985B50 GFxTextFormat::GetImageDesc
GFxTextHTMLImageTagDesc *(GFxTextFormat::*EmitTextFormatGetImageDesc())() const
{
    return &GFxTextFormat::GetImageDesc;
}

// FUNCTION: 0x00989810 GFxTextFormat::GFxTextFormat

// FUNCTION: 0x00991E40 GFxTextFormat::GetFontHandle
GFxFontHandle *(GFxTextFormat::*EmitTextFormatGetFontHandle())() const
{
    return &GFxTextFormat::GetFontHandle;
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

#pragma inline_depth(0)
void CopyConstructTextFormat(void *storage, const GFxTextFormat &source)
{
    ::new (storage) GFxTextFormat(source);
}

#pragma inline_depth()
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
