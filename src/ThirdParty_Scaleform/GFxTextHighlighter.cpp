// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextHighlight.h"
#include "gfx/Text/GFxTextEditorKit.h"
#include "gfx/GContainers.h"

struct HighlighterIdLess
{
    bool operator()(const GFxTextHighlightDesc &highlight, UInt id) const
    {
        return highlight.Id < id;
    }
};

template <>
unsigned GAlg::LowerBound<GTL::garray<GFxTextHighlightDesc>, UInt, const HighlighterIdLess &>(
    const GTL::garray<GFxTextHighlightDesc> &, const UInt &, const HighlighterIdLess &);
template <>
void GTL::garray_base<GFxTextHighlightDesc, GTL::garray<GFxTextHighlightDesc> >::insert(UPInt,
                                                                                        const GFxTextHighlightDesc &);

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
    const HighlighterIdLess compare;
    const UPInt index = GAlg::LowerBound<GTL::garray<GFxTextHighlightDesc>, UInt, const HighlighterIdLess &>(
        Highlighters, highlight->Id, compare);
    Highlighters.insert(index, *highlight);
    return &Highlighters[index];
}

// FUNCTION: 0x009DC5E0
GFxTextHighlightDesc *GFxTextHighlighter::CreateHighlighter(const GFxTextHighlightDesc &highlight)
{
    Invalidate();
    if (!GetHighlighterPtr(highlight.Id))
    {
        const HighlighterIdLess compare;
        const UPInt index = GAlg::LowerBound<GTL::garray<GFxTextHighlightDesc>, UInt, const HighlighterIdLess &>(
            Highlighters, highlight.Id, compare);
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
unsigned *__fastcall GFxTextHighlighter(unsigned *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    ((unsigned char *)p)[24] = 0;
    ((unsigned char *)p)[25] = 0;
    return p;
}
