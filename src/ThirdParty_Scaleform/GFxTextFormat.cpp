// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
#include <new>

#pragma inline_depth(0)
void ConstructGFxTextFormat(void* storage)
{
    ::new (storage) GFxTextFormat;
}

GFxTextFormat& AssignGFxTextFormat(GFxTextFormat& format, const GFxTextFormat& other)
{
    return format.operator=(other);
}
#pragma inline_depth()

// FUNCTION: 0x009255F0 GFxTextFormat::GFxTextFormat
// FUNCTION: 0x00925640 GFxTextFormat::~GFxTextFormat

// FUNCTION: 0x00925AC0 GFxTextFormat::operator=

// FUNCTION: 0x00984E60 GFxTextFormat::SetAlpha
#pragma inline_depth(0)
void SetTextFormatAlpha(GFxTextFormat& format, UInt8 alpha)
{
    format.GFxTextFormat::SetAlpha(alpha);
}
#pragma inline_depth()

// FUNCTION: 0x00985A50 GFxTextFormat::SetLetterSpacing
void (GFxTextFormat::*EmitTextLetterSpacing)(Float) = &GFxTextFormat::SetLetterSpacing;

// FUNCTION: 0x00985A80 GFxTextFormat::SetFontSize
void (GFxTextFormat::*EmitTextFontSize)(Float) = &GFxTextFormat::SetFontSize;

// FUNCTION: 0x00985B10 GFxTextFormat::SetImageDesc
void (GFxTextFormat::*EmitTextImageDesc)(GFxTextHTMLImageTagDesc*) = &GFxTextFormat::SetImageDesc;

// FUNCTION: 0x00985B50 GFxTextFormat::GetImageDesc
GFxTextHTMLImageTagDesc* (GFxTextFormat::*EmitTextFormatGetImageDesc)() const = &GFxTextFormat::GetImageDesc;

// FUNCTION: 0x00989810 GFxTextFormat::GFxTextFormat
#pragma inline_depth(0)
void CopyConstructTextFormat(void* storage, const GFxTextFormat& source)
{
    ::new (storage) GFxTextFormat(source);
}
#pragma inline_depth()

// FUNCTION: 0x00991E40 GFxTextFormat::GetFontHandle
GFxFontHandle* (GFxTextFormat::*EmitTextFormatGetFontHandle)() const = &GFxTextFormat::GetFontHandle;

// FUNCTION: 0x009A01D0
void GFxTextFormat::SetUrl(const char* url, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_strlen(url);
    Url.Resize(0);
    Url.AppendString(url, length);
    PresentMask |= PresentMask_Url;
}

// FUNCTION: 0x009A0220
void GFxTextFormat::SetUrl(const wchar_t* url, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_wcslen(url);
    Url.Resize(0);
    Url.AppendString(url, length);
    PresentMask |= PresentMask_Url;
}

// FUNCTION: 0x009A0260
void GFxTextFormat::SetUrl(const GFxString& url)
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

// FUNCTION: 0x009A0850
const GFxString& GFxTextFormat::GetFontList() const
{
    static GFxString empty;
    if (IsFontListSet())
        return FontList;
    return empty;
}

// FUNCTION: 0x009A0C20
void GFxTextFormat::SetFontList(const char* fonts, UPInt length)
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
void GFxTextFormat::SetFontList(const wchar_t* pfontList, UPInt fontListSz)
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
void GFxTextFormat::SetFontName(const char* text, UPInt length)
{
    if (length == GFC_MAX_UPINT)
        length = gfc_strlen(text);
    SetFontList(text, length);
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
