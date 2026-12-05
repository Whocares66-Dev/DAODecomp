// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextHighlight.h"
#include "gfx/Text/GFxTextEditorKit.h"
#include "gfx/GContainers.h"

template __declspec(noinline) void GTL::garray_base<GFxTextHighlightDesc, GTL::garray<GFxTextHighlightDesc> >::insert(
    UPInt, const GFxTextHighlightDesc &);

// Orders highlighters by id for the sorted insertion in CreateNewHighlighter/CreateHighlighter.
struct GFxTextHighlighterIdComparator
{
    int Compare(const GFxTextHighlightDesc &p1, UInt id) const
    {
        return (int)p1.Id - (int)id;
    }
};

// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

// FUNCTION: 0x009DBE60
bool GFxTextHighlighterPosIterator::IsFinished() const
{
    return CurGlyphIndex >= NumGlyphs;
}

// FUNCTION: 0x009DBE70 std::find_insertion_index_in_sorted_primitive_array
template SPInt GTL::find_insertion_index_in_sorted_primitive_array<GFxTextHighlighterIdComparator,
                                                                   GTL::garray<GFxTextHighlightDesc>, UInt>(
    const GTL::garray<GFxTextHighlightDesc> &, UPInt, const UInt &, const GFxTextHighlighterIdComparator &);

// FUNCTION: 0x009DBEF0
GFxTextHighlightDesc *GFxTextHighlighter::GetHighlighterPtr(UInt id)
{
    for (UPInt i = 0; i < Highlighters.size(); ++i)
    {
        if (Highlighters[i].Id == id)
            return &Highlighters[i];
    }
    return 0;
}

// FUNCTION: 0x009DBF30
void GFxTextHighlighter::UpdateGlyphIndices(const GFxTextCompositionString *composition)
{
    CorrectionLen = 0;
    CorrectionPos = 0;
    if (composition)
    {
        CorrectionPos = composition->GetPosition();
        CorrectionLen = composition->GetLength();
    }

    const UPInt count = Highlighters.size();
    Invalidate();
    for (UPInt i = 0; i < count; ++i)
    {
        GFxTextHighlightDesc &highlight = Highlighters[i];
        const UPInt start = highlight.StartPos;
        const UPInt length = highlight.Length;
        highlight.GlyphIndex = start;
        highlight.GlyphNum = length;
        if (CorrectionLen > 0)
        {
            if (highlight.ContainsPos(CorrectionPos))
            {
                if (highlight.Offset >= 0)
                    highlight.GlyphIndex = start + highlight.Offset;
                else
                    highlight.GlyphNum = length + CorrectionLen;
            }
            else if (start > CorrectionPos)
            {
                highlight.GlyphIndex = start + CorrectionLen;
            }
        }
    }
}

// FUNCTION: 0x009DBFD0
bool GFxTextHighlighter::HasUnderlineHighlight() const
{
    if (HasUnderline == 0)
    {
        HasUnderline = -1;
        for (UPInt i = 0, n = Highlighters.size(); i < n; ++i)
        {
            const GFxTextHighlightDesc &desc = Highlighters[i];
            if (desc.Info.HasUnderlineStyle())
            {
                HasUnderline = 1;
                break;
            }
        }
    }
    return HasUnderline == 1;
}

// FUNCTION: 0x009DC020
bool GFxTextHighlighterRangeIterator::IsFinished() const
{
    return !(CurRangeIndex < pManager->Highlighters.size() && CurDesc.GlyphNum != 0);
}

// FUNCTION: 0x009DC040 std::find_insertion_index_in_sorted_array
template SPInt GTL::find_insertion_index_in_sorted_array<GFxTextHighlighterIdComparator,
                                                         GTL::garray<GFxTextHighlightDesc>, UInt>(
    const GTL::garray<GFxTextHighlightDesc> &, const UInt &, const GFxTextHighlighterIdComparator &);

// FUNCTION: 0x009DC060
void GFxTextHighlightInfo::Append(const GFxTextHighlightInfo &other)
{
    if (other.HasUnderlineStyle())
        SetUnderlineStyle(other.GetUnderlineStyle());
    if (other.HasBackgroundColor())
    {
        const GColor color = other.BackgroundColor;
        Flags |= Flag_Background;
        BackgroundColor = color;
    }
    if (other.HasTextColor())
    {
        const GColor color = other.TextColor;
        Flags |= Flag_TextColor;
        TextColor = color;
    }
    if (other.HasUnderlineColor())
    {
        const GColor color = other.UnderlineColor;
        Flags |= Flag_UnderlineColor;
        UnderlineColor = color;
    }
}

// FUNCTION: 0x009DC0B0
void GFxTextHighlighterRangeIterator::InitCurDesc()
{
    GFxTextHighlightDesc desc;
    UPInt nearestNextPos;
    do
    {
        nearestNextPos = GFC_MAX_UPINT;
        for (UPInt i = 0, n = pManager->Highlighters.size(); i < n; ++i)
        {
            const GFxTextHighlightDesc &cur = pManager->Highlighters[i];
            if ((cur.Info.Flags & Flags) != 0)
            {
                if (cur.ContainsIndex(CurTextPos))
                {
                    if (desc.IsEmpty())
                    {
                        desc = cur;
                        desc.GlyphNum -= CurTextPos - desc.GlyphIndex;
                        desc.GlyphIndex = CurTextPos;
                        if (desc.GlyphIndex + desc.GlyphNum > nearestNextPos)
                        {
                            desc.GlyphNum = nearestNextPos - desc.GlyphIndex;
                            nearestNextPos = desc.GlyphIndex + desc.GlyphNum;
                        }
                    }
                    else if ((cur.Info.Flags & Flags) != Flags)
                    {
                        desc.Info.Append(cur.Info);
                        UPInt nextPos = GTL::gmin(cur.GlyphIndex + cur.GlyphNum, desc.GlyphIndex + desc.GlyphNum);
                        desc.GlyphNum = nextPos - desc.GlyphIndex;
                        nearestNextPos = desc.GlyphIndex + desc.GlyphNum;
                    }
                }
                if (cur.GlyphIndex > CurTextPos)
                {
                    nearestNextPos = GTL::gmin(nearestNextPos, cur.GlyphIndex);
                    if (!desc.IsEmpty() && desc.GlyphIndex + desc.GlyphNum > nearestNextPos)
                        desc.GlyphNum = nearestNextPos - desc.GlyphIndex;
                }
            }
        }
        CurDesc = desc;
        CurTextPos = nearestNextPos;
    } while (desc.IsEmpty() && nearestNextPos != GFC_MAX_UPINT);
}

// FUNCTION: 0x009DC280
GFxTextHighlightDesc GFxTextHighlighterRangeIterator::operator*()
{
    return CurDesc;
}

// FUNCTION: 0x009DC2D0
void GFxTextHighlighterRangeIterator::operator++(int)
{
    if (!IsFinished())
        InitCurDesc();
}

// FUNCTION: 0x009DC2F0
void GFxTextHighlighterPosIterator::InitCurDesc()
{
    if (!IsFinished())
    {
        GFxTextHighlightDesc desc;
        for (UPInt i = 0, n = pManager->Highlighters.size(); i < n; ++i)
        {
            const GFxTextHighlightDesc &highlighter = pManager->Highlighters[i];
            if (highlighter.ContainsIndex(CurGlyphIndex))
                desc.Info.Append(highlighter.Info);
        }
        CurDesc = desc;
        CurDesc.GlyphNum = 1;
    }
    else
    {
        CurDesc.Info.Flags = 0;
        CurDesc.GlyphNum = 0;
    }
    CurDesc.GlyphIndex = CurGlyphIndex;
    CurDesc.Id = 0;
}

// FUNCTION: 0x009DC3F0
void GFxTextHighlighterPosIterator::operator+=(UPInt amount)
{
    if (!IsFinished() && amount > 0)
    {
        CurGlyphIndex += amount;
        InitCurDesc();
    }
}

// FUNCTION: 0x009DC410
GFxTextHighlighterRangeIterator::GFxTextHighlighterRangeIterator(const GFxTextHighlighter *pmanager, UPInt startPos,
                                                                 UInt flags)
    : pManager(pmanager), CurTextPos(startPos), CurRangeIndex(0), Flags(flags)
{
    InitCurDesc();
}

// FUNCTION: 0x009DC460
GFxTextHighlighterPosIterator::GFxTextHighlighterPosIterator(const GFxTextHighlighter *pmanager, UPInt startPos,
                                                             UPInt len)
    : pManager(pmanager), CurGlyphIndex(startPos), NumGlyphs(len)
{
    InitCurDesc();
}

// FUNCTION: 0x009DC4A0
GFxTextHighlighterPosIterator GFxTextHighlighter::GetPosIterator(UPInt startPos, UPInt len) const
{
    return GFxTextHighlighterPosIterator(this, startPos, len);
}

// From src/ThirdParty_Scaleform/0x009DC4C0_FUN_009DC4C0.cpp
// FUNCTION: 0x009DC4C0
GFxTextHighlighterRangeIterator GFxTextHighlighter::GetRangeIterator(UPInt startPos, UInt flags) const
{
    return GFxTextHighlighterRangeIterator(this, startPos, flags);
}

// From src/ThirdParty_Scaleform/0x009DC4E0_FUN_009DC4E0.cpp
// FUNCTION: 0x009DC4E0 std::garray_base<GFxTextHighlightDesc,std::garray<GFxTextHighlightDesc> >::insert
template void GTL::garray_base<GFxTextHighlightDesc, GTL::garray<GFxTextHighlightDesc> >::insert(
    UPInt, const GFxTextHighlightDesc &);

// FUNCTION: 0x009DC580
GFxTextHighlightDesc *GFxTextHighlighter::CreateNewHighlighter(GFxTextHighlightDesc *highlight)
{
    Invalidate();
    UInt id;
    do
    {
        id = ++LastId;
    } while (GetHighlighterPtr(id));

    highlight->Id = id;
    const GFxTextHighlighterIdComparator cmp;
    const UPInt index = (UPInt)GTL::find_insertion_index_in_sorted_array(Highlighters, highlight->Id, cmp);
    Highlighters.insert(index, *highlight);
    return &Highlighters[index];
}

// FUNCTION: 0x009DC5E0
GFxTextHighlightDesc *GFxTextHighlighter::CreateHighlighter(const GFxTextHighlightDesc &highlight)
{
    Invalidate();
    if (!GetHighlighterPtr(highlight.Id))
    {
        const GFxTextHighlighterIdComparator cmp;
        const UPInt index = (UPInt)GTL::find_insertion_index_in_sorted_array(Highlighters, highlight.Id, cmp);
        Highlighters.insert(index, highlight);
        return &Highlighters[index];
    }
    return 0;
}

// FUNCTION: 0x009DC640
bool GFxTextHighlighter::FreeHighlighter(UInt id)
{
    const UPInt count = Highlighters.size();
    for (UPInt i = 0; i < count; ++i)
    {
        if (Highlighters[i].Id == id)
        {
            Highlighters.remove(i);
            Invalidate();
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x009DC6D0
GFxTextHighlighter::GFxTextHighlighter() : LastId(0), CorrectionPos(0), CorrectionLen(0), Valid(false), HasUnderline(0)
{
}
