// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDlist.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxFilterDesc.h"
#include "gfx/GFxCharacter.h"

// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS

// FUNCTION: 0x0096A4B0 std::garray<GFxDisplayList::DisplayEntry>::resize_impl
template void GTL::garray<GFxDisplayList::DisplayEntry>::resize_impl(size_t);

// FUNCTION: 0x009DABB0
int GFxDisplayList::FindDisplayIndex(int depthArg)
{
    int total = (int)DisplayObjectArray.size();
    if (total == 0)
        return 0;

    int step = total >> 1;
    int pos = step;
    for (;;)
    {
        step >>= 1;
        if (step < 1)
            step = 1;
        int found = DisplayObjectArray[pos].GetDepth();
        if (depthArg > found)
        {
            if (pos == total - 1)
                return total;
            pos += step;
        }
        else if (depthArg < found)
        {
            if (pos == 0 || depthArg > DisplayObjectArray[pos - 1].GetDepth())
                return pos;
            pos -= step;
        }
        else
        {
            while (pos != 0 && DisplayObjectArray[pos - 1].GetDepth() >= depthArg)
                pos--;
            return pos;
        }
    }
}

// FUNCTION: 0x009DAC30
int GFxDisplayList::GetDisplayIndex(int depthArg)
{
    int pos = FindDisplayIndex(depthArg);
    if (pos < (SInt)DisplayObjectArray.size() && GetDisplayObject(pos).GetDepth() == depthArg)
        return pos;
    return -1;
}

// FUNCTION: 0x009DAC60
GFxCharacter *GFxDisplayList::GetCharacterAtDepth(int depthArg)
{
    GFxCharacter *found;
    int pos = GetDisplayIndex(depthArg);
    if (pos == -1 || (found = DisplayObjectArray[pos].pCharacter.GetPtr())->GetDepth() != depthArg)
        return NULL;
    return found;
}

// FUNCTION: 0x009DAC90
int GFxDisplayList::GetLargestDepthInUse() const
{
    UPInt total = DisplayObjectArray.size();
    if (total != 0)
        return DisplayObjectArray[total - 1].GetDepth();
    return -1;
}

// FUNCTION: 0x009DACB0
GFxASCharacter *GFxDisplayList::GetCharacterByName(GASStringContext *psc, const GASString &name)
{
    if (name.IsEmpty())
        return NULL;

    GFxCharacter *match = NULL;
    int total = (int)DisplayObjectArray.size();
    if (psc->IsCaseSensitive())
    {
        for (int pos = 0; pos < total; pos++)
        {
            GFxCharacter *candidate = DisplayObjectArray[pos].pCharacter.GetPtr();
            if (candidate && candidate->GetName() == name)
            {
                match = candidate;
                break;
            }
        }
    }
    else
    {
        // SWF 6 and older compare names without case.
        name.ResolveLowercase();
        for (int pos = 0; pos < total; pos++)
        {
            GFxCharacter *candidate = DisplayObjectArray[pos].pCharacter.GetPtr();
            if (candidate)
            {
                const GASString &other = candidate->GetName();
                if (name.Compare_CaseInsensitive_Resolved(other))
                {
                    match = candidate;
                    break;
                }
            }
        }
    }
    return static_cast<GFxASCharacter *>(match);
}

// FUNCTION: 0x009DAD90
void GFxDisplayList::MoveDisplayObject(const GFxCharPosInfo &osArg)
{
    int wanted = osArg.Depth;
    UInt pos = FindDisplayIndex(wanted);
    if (pos >= (UInt)DisplayObjectArray.size())
        return;

    DisplayEntry &slot = DisplayObjectArray[pos];
    GFxCharacter *target = slot.pCharacter.GetPtr();
    if (target->GetDepth() != wanted)
        return;

    slot.MarkForRemove(0);
    if (target->GetAcceptAnimMoves())
    {
        if (osArg.HasCxform)
            target->SetCxform(osArg.ColorTransform);
        if (osArg.HasMatrix)
            target->SetMatrix(osArg.Matrix_1);
        if (osArg.BlendMode != GRenderer::Blend_None)
            target->SetBlendMode(osArg.BlendMode);
        if (osArg.TextFilter)
            target->SetFilters(*osArg.TextFilter);
        target->SetRatio(osArg.Ratio);
    }
}

// FUNCTION: 0x009DAE20
void GFxDisplayList::MarkAllEntriesForRemoval()
{
    UPInt total = DisplayObjectArray.size();
    for (UPInt idx = 0; idx < total; idx++)
    {
        if (!DisplayObjectArray[idx].pCharacter || DisplayObjectArray[idx].pCharacter->GetAcceptAnimMoves())
            DisplayObjectArray[idx].MarkForRemove(1);
    }
}

// FUNCTION: 0x009DAE60
void GFxDisplayList::AdvanceFrame(bool nextFrameArg, Float framePosArg)
{
    UPInt total = DisplayObjectArray.size();
    for (SInt pos = (SInt)total - 1; pos >= 0; pos--)
    {
        if (total != DisplayObjectArray.size())
            break;
        DisplayEntry &cur = DisplayObjectArray[pos];
        if (cur.CanAdvanceChar())
            cur.pCharacter.GetPtr()->AdvanceFrame(nextFrameArg, framePosArg);
        else
            cur.ClearJustLoaded();
    }
}

// FUNCTION: 0x009DAEB0
void GFxDisplayList::Display(GFxDisplayContext &context)
{
    UInt maskCount = 0;
    int maskTopDepth = 0;
    GRenderer *renderer = context.GetRenderer();
    for (UInt i = 0, count = (UInt)DisplayObjectArray.size(); i < count; i++)
    {
        GFxCharacter *ch = DisplayObjectArray[i].pCharacter;
        if (!ch->GetVisible() || ch->IsUsedAsMask() || ch->IsTopmostLevelFlagSet())
            continue;

        if (maskCount && ch->GetDepth() > maskTopDepth)
        {
            maskCount--;
            context.PopMask();
        }

        // Masks left over from a deeper nesting are erased first.
        if (context.MaskStackIndexMax > context.MaskStackIndex && context.MaskRenderCount == 0)
        {
            context.MaskRenderCount = 1;
            while (context.MaskStackIndexMax > context.MaskStackIndex)
            {
                if (context.MaskStackIndexMax <= GFxDisplayContext::Mask_MaxStackSize)
                {
                    renderer->BeginSubmitMask(GRenderer::Mask_Decrement);
                    context.MaskStack[context.MaskStackIndexMax - 1]->Display(context);
                    renderer->EndSubmitMask();
                    context.MaskStack[context.MaskStackIndexMax - 1] = 0;
                }
                context.MaskStackIndexMax--;
            }
            context.MaskRenderCount--;
        }

        if (ch->GetClipDepth() > 0 && context.MaskRenderCount == 0)
        {
            context.PushAndDrawMask(ch);
            maskTopDepth = ch->GetClipDepth();
            maskCount++;
        }
        else
        {
            renderer->PushBlendMode(ch->GetBlendMode());
            ch->Display(context);
            renderer->PopBlendMode();
        }
    }
    for (; maskCount > 0; maskCount--)
        context.PopMask();
}

// FUNCTION: 0x009DB020
void GFxDisplayList::PropagateMouseEvent(const GFxEventId &idArg)
{
    SInt pos = (SInt)DisplayObjectArray.size() - 1;
    while (pos >= 0)
    {
        GFxCharacter *cur = DisplayObjectArray[pos].pCharacter.GetPtr();
        if (cur->GetVisible())
        {
            cur->PropagateMouseEvent(idArg);
            if (pos >= (SInt)DisplayObjectArray.size())
                pos = (SInt)DisplayObjectArray.size();
        }
        pos--;
    }
}

// FUNCTION: 0x009DB070
void GFxDisplayList::PropagateKeyEvent(const GFxEventId &idArg, int *keyMaskArg)
{
    UPInt total = DisplayObjectArray.size();
    for (UPInt pos = 0; pos < total; ++pos)
    {
        GFxCharacter *cur = DisplayObjectArray[pos].pCharacter.GetPtr();
        if (!cur->GetVisible())
            continue;
        cur->PropagateKeyEvent(idArg, keyMaskArg);
        if (pos + 1 >= DisplayObjectArray.size())
            break;
    }
}

// From src/ThirdParty_Scaleform/0x009DB0C0_FUN_009DB0C0.cpp
// FUNCTION: 0x009DB0C0
void GFxDisplayList::VisitMembers(GASObjectInterface::MemberVisitor *pvisitor, UInt visitFlags) const
{
    GUNUSED(visitFlags);
    for (UPInt i = 0; i < DisplayObjectArray.size(); ++i)
    {
        GFxCharacter *ch = DisplayObjectArray[i].pCharacter.GetPtr();
        if (ch->IsASCharacter() && !ch->GetName().IsEmpty())
        {
            pvisitor->Visit(ch->GetName(), GASValue(ch->ToASCharacter()), 0);
        }
    }
}

// FUNCTION: 0x009DB160 GFxDisplayList::DisplayEntry::DisplayEntry

// FUNCTION: 0x009DB1A0 std::garray_base<GFxDisplayList::DisplayEntry>::remove
template void GTL::garray_base<GFxDisplayList::DisplayEntry, GTL::garray<GFxDisplayList::DisplayEntry> >::remove(UPInt);

// FUNCTION: 0x009DB200 std::garray_base<GFxDisplayList::DisplayEntry>::insert
template __declspec(noinline) void GTL::garray_base<
    GFxDisplayList::DisplayEntry,
    GTL::garray<GFxDisplayList::DisplayEntry> >::insert(UPInt, const GFxDisplayList::DisplayEntry &);

// FUNCTION: 0x009DB280
bool GFxDisplayList::SwapDepths(int depth1, int depth2)
{
    if (depth1 == depth2)
        return true;

    int index1 = GetDisplayIndex(depth1);
    if (index1 == -1)
        return false;

    int index2 = FindDisplayIndex(depth2);
    if (index2 < (int)DisplayObjectArray.size() && DisplayObjectArray[index2].GetDepth() == depth2)
    {
        GTL::gswap(DisplayObjectArray[index1], DisplayObjectArray[index2]);
        if (DisplayObjectArray[index1].pCharacter)
            DisplayObjectArray[index1].pCharacter->SetDepth(depth1);
    }
    else
    {
        DisplayEntry temp(DisplayObjectArray[index1]);
        DisplayObjectArray.remove(index1);
        if (index1 < index2)
            --index2;
        DisplayObjectArray.insert(index2, temp);
    }
    if (DisplayObjectArray[index2].pCharacter)
        DisplayObjectArray[index2].pCharacter->SetDepth(depth2);
    return true;
}

// FUNCTION: 0x009DB3F0
void GFxDisplayList::Clear()
{
    UPInt count = DisplayObjectArray.size();
    for (UPInt idx = 0; idx < count; idx++)
    {
        DisplayEntry &entry = DisplayObjectArray[idx];
        if (entry.pCharacter)
            entry.pCharacter->OnEventUnload();
        // Children can outlive the list; drop their parent link now.
        entry.pCharacter->SetParent(NULL);
    }
    DisplayObjectArray.clear();
}

// FUNCTION: 0x009DB440
void GFxDisplayList::RemoveEntryAtIndex(UInt indexArg)
{
    DisplayEntry &victim = DisplayObjectArray[indexArg];
    if (victim.pCharacter)
        victim.pCharacter->OnEventUnload();
    DisplayObjectArray.remove(indexArg);
}

// FUNCTION: 0x009DB470
void GFxDisplayList::AddDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch, bool replaceIfDepthIsOccupied)
{
    int depth = pos.Depth;
    int index = FindDisplayIndex(depth);

    if (replaceIfDepthIsOccupied)
    {
        if (index >= 0 && index < (int)DisplayObjectArray.size())
        {
            if (DisplayObjectArray[index].GetDepth() == depth)
            {
                RemoveEntryAtIndex(index);
            }
        }
    }

    ch->SetDepth(depth);

    DisplayEntry di;
    di.SetCharacter(ch);

    di.pCharacter->SetDepth(depth);
    di.pCharacter->SetCxform(pos.ColorTransform);
    di.pCharacter->SetMatrix(pos.Matrix_1);
    di.pCharacter->SetRatio(pos.Ratio);
    di.pCharacter->SetClipDepth(pos.ClipDepth);
    di.pCharacter->SetBlendMode(pos.BlendMode);
    if (pos.TextFilter)
        di.pCharacter->SetFilters(*pos.TextFilter);

    DisplayObjectArray.insert(index, di);
    ch->OnEventLoad();
}

// FUNCTION: 0x009DB570
void GFxDisplayList::ReplaceDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch)
{
    int depth = pos.Depth;
    unsigned index = FindDisplayIndex(depth);
    if (index >= DisplayObjectArray.size())
    {
        AddDisplayObject(pos, ch, true);
        return;
    }
    DisplayEntry &entry = DisplayObjectArray[index];
    if (entry.GetDepth() != depth)
    {
        AddDisplayObject(pos, ch, true);
        return;
    }

    GPtr<GFxCharacter> previous = entry.pCharacter;
    ch->SetDepth(depth);
    ch->Restart();
    entry.MarkForRemove(false);
    entry.SetCharacter(ch);

    ch->SetCxform(pos.HasCxform ? pos.ColorTransform : previous->GetCxform());
    ch->SetMatrix(pos.HasMatrix ? pos.Matrix_1 : previous->GetMatrix());
    ch->SetBlendMode(pos.BlendMode ? pos.BlendMode : previous->GetBlendMode());
    ch->SetRatio(pos.Ratio);
    ch->SetClipDepth(pos.ClipDepth);
    if (pos.TextFilter)
        ch->SetFilters(*pos.TextFilter);
}

// FUNCTION: 0x009DB6B0
void GFxDisplayList::RemoveDisplayObject(SInt depthArg, GFxResourceId idArg)
{
    UInt total = (UInt)DisplayObjectArray.size();
    int pos = FindDisplayIndex(depthArg);
    if ((UInt)pos >= total || GetCharacter(pos)->GetDepth() != depthArg)
        return;

    if (idArg != GFxResourceId::InvalidId)
    {
        while (GetCharacter(pos)->GetId() != idArg)
        {
            if (pos + 1 >= (int)total || GetCharacter(pos + 1)->GetDepth() != depthArg)
                return;
            pos++;
        }
    }
    RemoveEntryAtIndex(pos);
}

// FUNCTION: 0x009DB720
void GFxDisplayList::RemoveMarkedObjects()
{
    for (UInt idx = 0; idx < DisplayObjectArray.size(); idx++)
    {
        if (DisplayObjectArray[idx].IsMarkedForRemove())
        {
            RemoveEntryAtIndex(idx);
            idx--;
        }
    }
}
