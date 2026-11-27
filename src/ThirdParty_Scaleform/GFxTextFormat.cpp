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
