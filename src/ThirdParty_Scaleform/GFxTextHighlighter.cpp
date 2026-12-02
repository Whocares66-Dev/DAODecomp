// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextHighlight.h"
#include "gfx/Text/GFxTextEditorKit.h"
#include "gfx/GContainers.h"

template __declspec(noinline) 
void GTL::garray_base<GFxTextHighlightDesc, GTL::garray<GFxTextHighlightDesc> >::insert(UPInt,
                                                                                        const GFxTextHighlightDesc &);

// Orders highlighters by id for the sorted insertion in CreateNewHighlighter/CreateHighlighter.
struct GFxTextHighlighterIdComparator
{
    int Compare(const GFxTextHighlightDesc &p1, UInt id) const
    {
        return (int)p1.Id - (int)id;
    }
};

// FUNCTION: 0x009DBE70 std::find_insertion_index_in_sorted_primitive_array
template SPInt GTL::find_insertion_index_in_sorted_primitive_array<GFxTextHighlighterIdComparator,
                                                                   GTL::garray<GFxTextHighlightDesc>, UInt>(
    const GTL::garray<GFxTextHighlightDesc> &, UPInt, const UInt &, const GFxTextHighlighterIdComparator &);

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

// FUNCTION: 0x009DC040 std::find_insertion_index_in_sorted_array
template SPInt GTL::find_insertion_index_in_sorted_array<GFxTextHighlighterIdComparator,
                                                         GTL::garray<GFxTextHighlightDesc>, UInt>(
    const GTL::garray<GFxTextHighlightDesc> &, const UInt &, const GFxTextHighlighterIdComparator &);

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
