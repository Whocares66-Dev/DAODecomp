// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextCore.h"
#include <new>

#pragma inline_depth(0)
void ConstructGFxTextParagraphFormat(void *storage)
{
    ::new (storage) GFxTextParagraphFormat;
}
#pragma inline_depth()

// FUNCTION: 0x00920570 GFxTextParagraphFormat::GFxTextParagraphFormat
// FUNCTION: 0x009205B0 GFxTextParagraphFormat::~GFxTextParagraphFormat

// FUNCTION: 0x00984EA0 GFxTextParagraphFormat::SetTabStopsNum
void (GFxTextParagraphFormat::*EmitSetTabStopsNum)(UInt) = &GFxTextParagraphFormat::SetTabStopsNum;

// FUNCTION: 0x00984EC0 GFxTextParagraphFormat::operator==
bool (GFxTextParagraphFormat::*EmitCompareParagraphFormat)(const GFxTextParagraphFormat &) const =
    &GFxTextParagraphFormat::operator==;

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
