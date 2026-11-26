// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxFontManager.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include <string.h>

// FUNCTION: 0x0096CA80
GFxSprite::GFxSprite(GFxTimelineDef* defArg, GFxMovieDefImpl* defImplArg,
                     GFxMovieRoot* prArg, GFxASCharacter* parentArg,
                     GFxResourceId idArg, bool loadedSeparatelyArg)
    : GFxASCharacter(defImplArg, parentArg, idArg),
      pDef(defArg),
      pRoot(prArg),
      pScale9Grid(0),
      PlayStatePriv(GFxMovie::Playing),
      CurrentFrame(0),
      Level(-1),
      pRootNode(0),
      pHitArea(0),
      unk1C0(0),
      unk1C4(0),
      Flags(0),
      MouseStatePriv(UP)
{
    pMaskCharacter = NULL;

    if (defArg->GetResourceType() == GFxResource::RT_SpriteDef)
    {
        GFxSpriteDef* spVar = static_cast<GFxSpriteDef*>(defArg);
        SetScale9Grid(spVar->GetScale9Grid());
        Flags |= 0x40;
    }

    ASEnvironment.SetTargetOnConstruct(this);

    SetUpdateFrame(true);
    SetHasLoopedPriv(false);

    SetLockRoot(false);
    SetLoadedSeparately(loadedSeparatelyArg);

    bool importFlagVar = parentArg && !loadedSeparatelyArg &&
        (parentArg->GetResourceMovieDef() != defImplArg);

    if (loadedSeparatelyArg || !parentArg || importFlagVar)
    {
        GFxMovieDefRootNode* nodeVar = pRoot->RootMovieDefNodes.GetFirst();

        while (!pRoot->RootMovieDefNodes.IsNull(nodeVar))
        {
            if ((nodeVar->pDefImpl == pDefImpl) && (nodeVar->ImportFlag == importFlagVar))
            {
                nodeVar->SpriteRefCount++;
                pRootNode = nodeVar;
                break;
            }
            nodeVar = nodeVar->pNext;
        }

        if (!pRootNode)
        {
            pRootNode = new GFxMovieDefRootNode(pDefImpl, importFlagVar);

            pRootNode->BytesLoaded = pDefImpl->GetBytesLoaded();
            pRootNode->LoadingFrame = importFlagVar ? 0 : pDefImpl->GetLoadingFrame();

            pRootNode->pFontManager = *new GFxFontManager(pDefImpl, prArg->pFontManagerStates);
            pRoot->RootMovieDefNodes.PushFront(pRootNode);
        }
    }

    UInt frameCountVar = pDef->GetFrameCount();

    InitActionsExecuted.resize(frameCountVar);
    memset(&InitActionsExecuted[0], 0, sizeof(InitActionsExecuted[0]) * frameCountVar);

    pProto = GetGC()->GetPrototype(GASBuiltin_MovieClip);
}
