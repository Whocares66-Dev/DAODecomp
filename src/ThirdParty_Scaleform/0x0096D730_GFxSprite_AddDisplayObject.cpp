// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxButton.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxTransform.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxMatrix.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxDlist.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxBitmapData.h"

void GFx_InitializeClassInstance(const GASFnCall& fnArg);
void GFx_FindClassAndInitializeClassInstance(const GASFnCall& fnArg);
void GFx_InitObjectMembers(const GASFnCall& fnArg);

// FUNCTION: 0x0096D730
GFxCharacter* GFxSprite::AddDisplayObject(
    const GFxCharPosInfo &osArg,
    const GASString &nameArg,
    const GTL::garray<GFxSwfEvent*>& eventHandlersArg,
    const GASObjectInterface *initSourceArg,
    bool replaceIfDepthIsOccupiedArg, UInt createFrameArg,
    bool laceObjectArg,
    GFxCharacterCreateInfo* charCreateOverrideArg,
    GFxASCharacter* origCharArg)
{
    GFxCharacterCreateInfo ccinfoVar = charCreateOverrideArg ? *charCreateOverrideArg :
        pDefImpl->GetCharacterCreateInfo(osArg.CharacterId);
    if (!ccinfoVar.pCharDef)
    {
        LogError("GFxSprite::AddDisplayObject(): unknown cid = %d\n", osArg.CharacterId.GetIdIndex());
        return NULL;
    }

    GFxCharacter* existingCharVar = DisplayList.GetCharacterAtDepth(osArg.Depth);

    if (laceObjectArg)
    {
        if (existingCharVar && !existingCharVar->GetAcceptAnimMoves())
            return NULL;

        if (existingCharVar &&
            (existingCharVar->GetId() == osArg.CharacterId) &&
            ((nameArg.IsEmpty() && existingCharVar->GetName().IsEmpty()) ||
             (nameArg.IsEmpty() && existingCharVar->IsASCharacter() && ((GFxASCharacter*)existingCharVar)->HasInstanceBasedName()) ||
             (!nameArg.IsEmpty() && existingCharVar->GetName() == nameArg)))
        {
            if (existingCharVar->GetCreateFrame() == CurrentFrame)
            {
                if (!osArg.HasCxform && !existingCharVar->GetCxform().IsIdentity())
                {
                    GFxCharPosInfo newPosVar = osArg;
                    newPosVar.HasCxform = true;
                    newPosVar.ColorTransform.SetIdentity();
                    MoveDisplayObject(newPosVar);
                }
                else
                    MoveDisplayObject(osArg);
                return NULL;
            }

            replaceIfDepthIsOccupiedArg = 1;
        }
    }
    else
    {
        replaceIfDepthIsOccupiedArg = 1;
    }
    SetDirtyFlag();

    GPtr<GFxCharacter> chVar = *ccinfoVar.pCharDef->CreateCharacterInstance(this, osArg.CharacterId,
        ccinfoVar.pBindDefImpl);
    GFxASCharacter* scriptChVar = chVar->ToASCharacter();
    GFxSprite* spriteChVar = scriptChVar ? scriptChVar->ToSprite() : 0;
    bool nameSetVar = 0;

    chVar->SetScale9GridExists(false);

    const GFxASCharacter* arentVar = chVar->GetParent();
    while (arentVar)
    {
        if (arentVar->GetScale9Grid())
        {
            chVar->SetScale9GridExists(true);
            chVar->PropagateScale9GridExists();
            break;
        }
        arentVar = arentVar->GetParent();
    }

    if (scriptChVar)
    {
        if (!nameArg.IsEmpty())
        {
            chVar->SetName(nameArg);
            nameSetVar = 1;
        }

        if (origCharArg)
        {
            scriptChVar->CloneInternalData(origCharArg);
        }
    }

    chVar->SetCreateFrame((createFrameArg == GFC_MAX_UINT) ? CurrentFrame : createFrameArg);

    bool needConstructVar = true;
    GFxMovieRoot* rootVar = GetMovieRoot();
    if (scriptChVar)
    {
        for (UPInt iVar = 0, nVar = eventHandlersArg.size(); iVar < nVar; iVar++)
        {
            eventHandlersArg[iVar]->AttachTo(scriptChVar);

            if (spriteChVar && eventHandlersArg[iVar]->Event.IsButtonEvent())
                spriteChVar->SetHasButtonHandlers(true);

            if (laceObjectArg)
            {
                if (eventHandlersArg[iVar]->Event.Id == GFxEventId::Event_Initialize)
                {
                    GASActionBufferData* actionOpDataVar = eventHandlersArg[iVar]->pActionOpData;
                    if (actionOpDataVar && !actionOpDataVar->IsNull())
                    {
                        GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Initialize);
                        if (peVar)
                        {
                            GPtr<GASActionBuffer> buffVar =
                                *new GASActionBuffer(scriptChVar->GetASEnvironment()->GetSC(),
                                    actionOpDataVar);
                            peVar->SetAction(scriptChVar, buffVar);
                        }
                    }
                }
            }
        }
    }

    UInt sessionIdVar = 0;
    if (scriptChVar)
    {
        GASGlobalContext* gctxtVar = this->GetGC();

        GASFunctionRef ctorFuncVar;
        const GFxString* symbolNameVar = chVar->GetResourceMovieDef()->GetNameOfExportedResource(ccinfoVar.pCharDef->GetId());

        UInt oldSessionIdVar;
        sessionIdVar = rootVar->ActionQueue.StartNewSession(&oldSessionIdVar);

        if (symbolNameVar)
        {
            GASString symbolNamePtrVar = GetASEnvironment()->CreateString(*symbolNameVar);

            if (gctxtVar->FindRegisteredClass(GetASEnvironment()->GetSC(), symbolNamePtrVar, &ctorFuncVar))
            {
                GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Initialize);
                GASValueArray aramsVar;
                aramsVar.push_back(ctorFuncVar);
                if (peVar) peVar->SetAction(scriptChVar, GFx_InitializeClassInstance, &aramsVar);

                {
                    GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                    if (peVar) peVar->SetAction(scriptChVar, GFxEventId::Event_Construct);
                    needConstructVar = false;
                }

                if (GetVersion() >= 6 && initSourceArg && scriptChVar)
                {
                    aramsVar.resize(0);
                    GASValue vVar;
                    vVar.SetAsObjectInterface(const_cast<GASObjectInterface*>(initSourceArg));
                    aramsVar.push_back(vVar);
                    GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                    if (peVar) peVar->SetAction(scriptChVar, GFx_InitObjectMembers, &aramsVar);
                }

                peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                if (peVar) peVar->SetAction(scriptChVar, ctorFuncVar);
            }
            else if (laceObjectArg)
            {
                GASValueArray aramsVar;
                aramsVar.push_back(GASValue(symbolNamePtrVar));

                GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                if (peVar) peVar->SetAction(scriptChVar, GFx_FindClassAndInitializeClassInstance, &aramsVar);
                needConstructVar = false;
            }
            else
            {
                if (GetVersion() >= 6 && initSourceArg && scriptChVar)
                {
                    GASValueArray aramsVar;
                    GASValue vVar;
                    vVar.SetAsObjectInterface(const_cast<GASObjectInterface*>(initSourceArg));
                    aramsVar.push_back(vVar);
                    GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
                    if (peVar) peVar->SetAction(scriptChVar, GFx_InitObjectMembers, &aramsVar);
                }
            }
        }
        if (laceObjectArg && needConstructVar)
        {
            GFxMovieRoot::ActionEntry* peVar = rootVar->InsertEmptyAction(GFxMovieRoot::AP_Construct);
            if (peVar) peVar->SetAction(scriptChVar, GFxEventId::Event_Construct);
        }
        rootVar->ActionQueue.RestoreSession(oldSessionIdVar);
    }

    DisplayList.AddDisplayObject(osArg, chVar.GetPtr(), replaceIfDepthIsOccupiedArg);

    if (nameSetVar)
        rootVar->ResolveStickyVariables(scriptChVar);

    if (scriptChVar)
    {
        if (!laceObjectArg)
            rootVar->DoActionsForSession(sessionIdVar);

        if (nameSetVar && nameArg == ASEnvironment.GetBuiltin(GASBuiltin_hitArea))
            SetHitArea(scriptChVar);
    }

    return chVar.GetPtr();
}
