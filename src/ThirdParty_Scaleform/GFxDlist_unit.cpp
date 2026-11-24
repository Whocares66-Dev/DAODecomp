// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLog.h"
#include "gfx/GFxPlayer.h"

#include "gfx/GFxDlist.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxFilterDesc.h"
// FUNCTION: 0x009DABB0
int GFxDisplayList::FindDisplayIndex(int depthArg)
{
    int sizeVar = (int)DisplayObjectArray.size();
    if (sizeVar == 0)
    return 0;

    int jumpVar = sizeVar >> 1;
    int indexVar = jumpVar;
    for (;;)
    {
        jumpVar >>= 1;
        if (jumpVar < 1) jumpVar = 1;

        if (depthArg > DisplayObjectArray[indexVar].GetDepth())
        {
            if (indexVar == sizeVar - 1)
            {
                indexVar = sizeVar;
                break;
            }
            indexVar += jumpVar;
        }
        else if (depthArg < DisplayObjectArray[indexVar].GetDepth())
        {
            if (indexVar == 0
            || depthArg > DisplayObjectArray[indexVar - 1].GetDepth())
            {
                break;
            }
            indexVar -= jumpVar;
        }
        else
        {

            for (;;)
            {
                if (indexVar == 0
                || DisplayObjectArray[indexVar - 1].GetDepth() < depthArg)
                {
                    break;
                }
                indexVar--;
            }
            GASSERT(DisplayObjectArray[indexVar].GetDepth() == depthArg);
            GASSERT(indexVar == 0 || DisplayObjectArray[indexVar - 1].GetDepth() < depthArg);
            break;
        }
    }

    GASSERT(indexVar >= 0 && indexVar <= sizeVar);

    return indexVar;
}

// FUNCTION: 0x009DAC30
int GFxDisplayList::GetDisplayIndex(int depthArg)
{
    int indexVar = FindDisplayIndex(depthArg);
    if (indexVar >= (SInt)DisplayObjectArray.size()
    || GetDisplayObject(indexVar).GetDepth() != depthArg)
    {

        return -1;
    }
    return indexVar;
}

// FUNCTION: 0x009DAC60
GFxCharacter* GFxDisplayList::GetCharacterAtDepth(int depthArg)
{
    int indexVar = GetDisplayIndex(depthArg);
    if (indexVar != -1)
    {
        GFxCharacter* chVar = DisplayObjectArray[indexVar].pCharacter.GetPtr();
        if (chVar->GetDepth() == depthArg)
        {
            return chVar;
        }
    }

    return NULL;
}

// FUNCTION: 0x009DAC90
int GFxDisplayList::GetLargestDepthInUse() const
{

    UPInt sizeVar = DisplayObjectArray.size();
    return sizeVar ? DisplayObjectArray[sizeVar-1].GetDepth() : -1;
}

// FUNCTION: 0x009DAD90
void GFxDisplayList::MoveDisplayObject(const GFxCharPosInfo &osArg)
{
    int depthVar = osArg.Depth;
    UInt sizeVar = (UInt)DisplayObjectArray.size();
    int indexVar = FindDisplayIndex(depthVar);

    if (((UInt)indexVar) >= sizeVar)
    {
        if (sizeVar <= 0)
        GFC_DEBUG_WARNING(1, "MoveDisplayObject() - no objects on display list");
        else
        GFC_DEBUG_WARNING1(1, "MoveDisplayObject() - can't find object at depth %d", depthVar);
        return;
    }

    DisplayEntry& diVar = DisplayObjectArray[indexVar];
    GFxCharacter* chVar = diVar.pCharacter.GetPtr();
    if (chVar->GetDepth() != depthVar)
    {
        GFC_DEBUG_WARNING1(1, "MoveDisplayObject() - no object at depth %d", depthVar);
        return;
    }

    diVar.MarkForRemove(0);

    if (!chVar->GetAcceptAnimMoves())
    {

        return;
    }

    if (osArg.HasCxform)
    chVar->SetCxform(osArg.ColorTransform);
    if (osArg.HasMatrix)
    chVar->SetMatrix(osArg.Matrix_1);
    if (osArg.BlendMode != GRenderer::Blend_None)
    chVar->SetBlendMode(osArg.BlendMode);
    if (osArg.TextFilter)
    chVar->SetFilters(*osArg.TextFilter);

    chVar->SetRatio(osArg.Ratio);

}

// FUNCTION: 0x009DB6B0
void GFxDisplayList::RemoveDisplayObject(SInt depthArg, GFxResourceId idArg)
{
    UInt sizeVar = (UInt)DisplayObjectArray.size();
    int indexVar = FindDisplayIndex(depthArg);

    if ( (((UInt)indexVar) >= sizeVar) || (GetCharacter(indexVar)->GetDepth() != depthArg) )
    {

        GFC_DEBUG_WARNING1(1, "RemoveDisplayObject - no GFxCharacter at depth %d", depthArg);
        return;
    }

    GASSERT(GetCharacter(indexVar)->GetDepth() == depthArg);

    if (idArg != GFxResourceId::InvalidId)
    {

        for (;;)
        {
            if (GetCharacter(indexVar)->GetId() == idArg)
            {
                break;
            }
            if (indexVar + 1 >= (int)sizeVar
            || GetCharacter(indexVar + 1)->GetDepth() != depthArg)
            {

                GFC_DEBUG_WARNING2(1, "RemoveDisplayObject - no GFxCharacter at depth %d with id %d", depthArg, idArg.GetIdValue());
                return;
            }
            indexVar++;
        }
        GASSERT((UInt)indexVar < sizeVar);
        GASSERT(GetCharacter(indexVar)->GetDepth() == depthArg);
        GASSERT(GetCharacter(indexVar)->GetId() == idArg);
    }

    RemoveEntryAtIndex(indexVar);
}

// FUNCTION: 0x009DAE20
void GFxDisplayList::MarkAllEntriesForRemoval()
{
    UPInt iVar, nVar = DisplayObjectArray.size();
    for (iVar = 0; iVar < nVar; iVar++)
    {

        if (!DisplayObjectArray[iVar].pCharacter || DisplayObjectArray[iVar].pCharacter->GetAcceptAnimMoves())
        DisplayObjectArray[iVar].MarkForRemove(1);
    }
}

// FUNCTION: 0x009DB720
void GFxDisplayList::RemoveMarkedObjects()
{

    for (UInt iVar = 0; iVar < DisplayObjectArray.size(); iVar++)
    {
        if (DisplayObjectArray[iVar].IsMarkedForRemove())
        {
            RemoveEntryAtIndex(iVar);
            iVar--;
        }
    }
}

// FUNCTION: 0x009DB440
void GFxDisplayList::RemoveEntryAtIndex(UInt indexArg)
{
    DisplayEntry & dobjVar = DisplayObjectArray[indexArg];
    if (dobjVar.pCharacter)
    dobjVar.pCharacter->OnEventUnload();
    DisplayObjectArray.remove(indexArg);
}

// FUNCTION: 0x009DAE60
void GFxDisplayList::AdvanceFrame(bool nextFrameArg, Float framePosArg)
{

    UPInt nVar = DisplayObjectArray.size();

    for (SInt iVar = (SInt)(nVar - 1); iVar >= 0; iVar--)
    {

        if (nVar != DisplayObjectArray.size())
        {
            GFC_DEBUG_WARNING(1, "GFxPlayer bug - dlist size changed due to GFxCharacter actions, bailing on update!");
            break;
        }

        DisplayEntry & dobjVar = DisplayObjectArray[iVar];

        if (dobjVar.CanAdvanceChar())
        {
            GFxCharacter* chVar = dobjVar.pCharacter.GetPtr();
            GASSERT(chVar);
            chVar->AdvanceFrame(nextFrameArg, framePosArg);
        }
        else
        {

            dobjVar.ClearJustLoaded();
        }
    }
}

// FUNCTION: 0x009DB020
void GFxDisplayList::PropagateMouseEvent(const GFxEventId& idArg)
{

    for (SInt iVar = (SInt)(DisplayObjectArray.size() - 1); iVar >= 0; iVar--)
    {
        DisplayEntry& dobjVar = DisplayObjectArray[iVar];
        GFxCharacter* chVar = dobjVar.pCharacter.GetPtr();
        GASSERT(chVar);

        if (!chVar->GetVisible())
        continue;

        chVar->PropagateMouseEvent(idArg);

        if (iVar >= (SInt)DisplayObjectArray.size())
        iVar = (SInt)DisplayObjectArray.size();
    }
}

// FUNCTION: 0x009DB070
void GFxDisplayList::PropagateKeyEvent(const GFxEventId& idArg, int* keyMaskArg)
{

    for (UPInt iVar = 0, nVar = DisplayObjectArray.size(); iVar < nVar; ++iVar)
    {
        DisplayEntry& dobjVar = DisplayObjectArray[iVar];
        GFxCharacter* chVar = dobjVar.pCharacter.GetPtr();
        GASSERT(chVar);

        if (!chVar->GetVisible())
        continue;

        chVar->PropagateKeyEvent(idArg, keyMaskArg);

        if (iVar + 1 >= DisplayObjectArray.size())
        break;
    }
}

