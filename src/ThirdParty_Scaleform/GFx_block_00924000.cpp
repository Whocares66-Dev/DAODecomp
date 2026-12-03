// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/Text/GFxStyledText.h"
#include "gfx/Text/GFxStyleSheet.h"
#include "gfx/Text/GFxTextDocView.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace
{
struct LinkMouseSlot
{
    UPInt Index;
    bool Hover, Active;
    UInt8 Reserved[2];
};

__forceinline LinkMouseSlot *MouseSlots(GFxEditTextCharacter::CSSHolder *css)
{
    return reinterpret_cast<LinkMouseSlot *>(&css->UrlZones + 1);
}

__forceinline UInt32 &ZoneActive(GFxEditTextCharacter::CSSHolder::UrlZone &zone)
{
    return reinterpret_cast<UInt32 *>(&zone.SavedFmt + 1)[0];
}

__forceinline UInt32 &ZoneHover(GFxEditTextCharacter::CSSHolder::UrlZone &zone)
{
    return reinterpret_cast<UInt32 *>(&zone.SavedFmt + 1)[1];
}

#pragma inline_depth(0)
__forceinline bool FindUrlRange(GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> *ranges, UPInt count,
                                const GRange *pair, UPInt &i)
{
    do
    {
        if (ranges->Intersects(*pair))
            return true;
        ++i;
        ++ranges;
    } while (i < count);
    return false;
}
#pragma inline_depth()
} // namespace

struct LinkStyleEditText : GFxEditTextCharacter
{
    void ApplyLinkStyle(unsigned action, unsigned index, const GRange *pair) throw();
};

// From src/ThirdParty_Scaleform/0x00925E10_FUN_00925E10.cpp
// FUNCTION: 0x00925E10
void LinkStyleEditText::ApplyLinkStyle(unsigned action, unsigned index, const GRange *pair) throw()
{
    CSSHolder *s = pCSS.pObject;
    if (!s || !s->pASStyleSheet)
        return;

    const char *style = 0;
    GRangeData<CSSHolder::UrlZone> *range;
    switch (action)
    {
    case 0: {
        unsigned slot = index;
        if (MouseSlots(s)[slot].Index > 0)
        {
            if (MouseSlots(s)[slot].Active)
                return;
            MouseSlots(s)[slot].Active = true;
            range = &pCSS->UrlZones.Ranges[MouseSlots(pCSS.pObject)[slot].Index - 1];
            if (ZoneActive(range->GetData()) > 0)
            {
                _ReadWriteBarrier();
                ++ZoneActive(range->GetData());
                return;
            }
        }
        else
        {
            UPInt count = s->UrlZones.Ranges.size();
            UPInt i = 0;
            if (i >= count)
                return;
            if (!FindUrlRange(&s->UrlZones.Ranges[0], count, pair, i))
                return;
            GRangeData<CSSHolder::UrlZone> *base = &pCSS->UrlZones.Ranges[0];
            range = base + i;
            MouseSlots(pCSS.pObject)[slot].Index = ++i;
            MouseSlots(pCSS.pObject)[slot].Active = true;
        }

        if (!range)
            return;
        if (ZoneActive(range->GetData())++)
            return;
        style = "a:active";
        break;
    }
    case 1: {
        if (MouseSlots(s)[index].Index <= 0 || !MouseSlots(s)[index].Active)
            return;
        MouseSlots(pCSS.pObject)[index].Active = false;
        {
            UPInt i = MouseSlots(pCSS.pObject)[index].Index - 1;
            if (!MouseSlots(pCSS.pObject)[index].Hover)
                MouseSlots(pCSS.pObject)[index].Index = 0;
            range = &pCSS->UrlZones.Ranges[i];
        }

        if (ZoneActive(range->GetData()) > 0)
        {
            _ReadWriteBarrier();
            --ZoneActive(range->GetData());
            _ReadWriteBarrier();
            if (ZoneActive(range->GetData()) != 0)
                return;
            if (ZoneHover(range->GetData()) > 0)
                style = "a:hover";
        }
        break;
    }
    case 2: {
        unsigned slot = index;
        if (MouseSlots(s)[slot].Index > 0)
        {
            if (MouseSlots(s)[slot].Hover)
                return;
            MouseSlots(s)[slot].Hover = true;
            range = &pCSS->UrlZones.Ranges[MouseSlots(pCSS.pObject)[slot].Index - 1];
            if (ZoneHover(range->GetData()) > 0)
            {
                _ReadWriteBarrier();
                ++ZoneHover(range->GetData());
                return;
            }
        }
        else
        {
            UPInt count = s->UrlZones.Ranges.size();
            UPInt i = 0;
            if (i >= count)
                return;
            if (!FindUrlRange(&s->UrlZones.Ranges[0], count, pair, i))
                return;
            GRangeData<CSSHolder::UrlZone> *base = &pCSS->UrlZones.Ranges[0];
            range = base + i;
            MouseSlots(pCSS.pObject)[slot].Index = ++i;
            MouseSlots(pCSS.pObject)[slot].Hover = true;
        }

        if (!range || ZoneActive(range->GetData()))
            return;
        if (ZoneHover(range->GetData())++)
            return;
        style = "a:hover";
        break;
    }
    case 3: {
        if (MouseSlots(s)[index].Index <= 0 || !MouseSlots(s)[index].Hover)
            return;
        MouseSlots(pCSS.pObject)[index].Hover = false;
        range = &pCSS->UrlZones.Ranges[MouseSlots(pCSS.pObject)[index].Index - 1];
        if (!MouseSlots(pCSS.pObject)[index].Active)
            MouseSlots(pCSS.pObject)[index].Index = 0;

        if (ZoneHover(range->GetData()) > 0)
        {
            _ReadWriteBarrier();
            --ZoneHover(range->GetData());
            _ReadWriteBarrier();
            if (ZoneHover(range->GetData()) != 0)
                return;
            if (ZoneActive(range->GetData()) > 0)
                style = "a:active";
        }
        break;
    }
    default:
        return;
    }

    if (range->GetData().SavedFmt)
    {
        UPInt start = range->Index, end = start + range->Length;
        GFxTextDocView *document = pDocument;
        document->GetStyledText()->Remove(start, end >= start ? end - start : 0);
        const GFxStyledText *oldText = reinterpret_cast<const GFxStyledText *>(range->GetData().SavedFmt.GetPtr());
        document = pDocument;
        document->GetStyledText()->InsertStyledText(*oldText, start, GFC_MAX_UPINT);
    }

    if (style)
    {
        const GFxTextStyle *selected =
            pCSS->pASStyleSheet->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, style);
        if (selected)
        {
            const GFxTextStyle *anchor =
                pCSS->pASStyleSheet->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, "a");
            const GFxTextStyle *link =
                pCSS->pASStyleSheet->GetTextStyleManager()->GetStyle(GFxTextStyleKey::CSS_Tag, "a:link");
            GFxTextFormat format;
            if (anchor)
                format = format.Merge(anchor->TextFormat);
            if (link)
                format = format.Merge(link->TextFormat);
            format = format.Merge(selected->TextFormat);
            pDocument->SetTextFormat(format, range->Index, range->Index + range->Length);
        }
    }
}

template __declspec(noinline) void GTL::garray_base<
    GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone>,
    GTL::garray<GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> > >::
    insert(UPInt, const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);

// From src/ThirdParty_Scaleform/0x00927110_FUN_00927110.cpp
// FUNCTION: 0x00927110 GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter
template void GRangeDataArray<GFxEditTextCharacter::CSSHolder::UrlZone>::Iterator::InsertAfter(
    const GRangeData<GFxEditTextCharacter::CSSHolder::UrlZone> &);
