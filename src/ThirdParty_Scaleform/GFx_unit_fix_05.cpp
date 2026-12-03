// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Updates the associated hit-area owner and maintains its reference in the root's array.
// From src/ThirdParty_Scaleform/0x0096BB70_FUN_0096BB70.cpp
// FUNCTION: 0x0096BB70
void GFxSprite::SetHitArea(GFxASCharacter *phitArea)
{
    GFxSprite *old = GetHitArea();
    if (old)
        old->pHitAreaHolder = 0;
    SPInt idx = GetHitAreaIndex();
    if (phitArea)
    {
        GFxCharacterHandle *h = phitArea->GetCharacterHandle();
        if (h)
            h->AddRef();
        if (pHitArea)
            pHitArea->Release();
        pHitArea = h;
        if (idx == -1)
        {
            if (((unsigned __int64)(unsigned)this << 32) != 0)
                AddRef();
            GPtr<GFxSprite> self = *this;
            pRoot->SpritesWithHitArea.push_back(self);
        }
        static_cast<GFxSprite *>(phitArea)->pHitAreaHolder = this;
    }
    else
    {
        if (pHitArea)
            pHitArea->Release();
        pHitArea = 0;
        if (idx > -1)
            pRoot->SpritesWithHitArea.remove(idx);
    }
}

// Initializes settings and retains three optional references.
// From src/ThirdParty_Scaleform/0x0097A130_FUN_0097A130.cpp
// FUNCTION: 0x0097A130
GFxFontGlyphPacker::GFxFontGlyphPacker(GFxFontPackParams *params, GFxImageCreator *pimageCreator,
                                       GFxRenderConfig *prenderConfig, GFxLog *plog, GFxResourceId *ptextureIdGen,
                                       bool threadedLoading)
    : pFontPackParams(params), pTextureIdGen(ptextureIdGen), pImageCreator(pimageCreator), pRenderConfig(prenderConfig),
      pLog(plog), ThreadedLoading(threadedLoading)
{
    if (pFontPackParams)
        pFontPackParams->GetTextureConfig(&PackTextureConfig);
    Packer.SetWidth(PackTextureConfig.TextureWidth);
    Packer.SetHeight(PackTextureConfig.TextureHeight);
}

// Adds a display object to the enclosing sprite and returns its associated object.
// From src/ThirdParty_Scaleform/0x0097ED80_FUN_0097ED80.cpp
// FUNCTION: 0x0097ED80
GFxASCharacter *GFxASCharacter::CloneDisplayObject(const GASString &newname, SInt depth,
                                                   const GASObjectInterface *psource)
{
    GFxSprite *parent = GetParent()->ToSprite();
    if (parent && (UInt)depth <= 0x7EFFFFFD)
    {
        GTL::garray<GFxSwfEvent *> emptyEvents;
        GFxCharPosInfo pos(Id, depth, true, GetCxform(), true, GetMatrix(), GetRatio(), GetClipDepth(),
                           GRenderer::Blend_None);
        return parent->AddDisplayObject(pos, newname, emptyEvents, psource, true, GFC_MAX_UINT, false, 0, this)
            ->ToASCharacter();
    }
    return 0;
}

// Copies state and transfers the referenced object from the source.
// From src/ThirdParty_Scaleform/0x0097FA40_FUN_0097FA40.cpp
// FUNCTION: 0x0097FA40
void GFxASCharacter::CopyPhysicalProperties(GFxASCharacter *poldChar)
{
    SetDepth(poldChar->GetDepth());
    SetCxform(poldChar->GetCxform());
    SetMatrix(poldChar->GetMatrix());
    EventHandlers = poldChar->EventHandlers;
    if (poldChar->pGeomData)
        SetGeomData(*poldChar->pGeomData);
    pNameHandle = poldChar->pNameHandle;
    poldChar->pNameHandle = 0;
    if (pNameHandle)
        pNameHandle->pCharacter = this;
}
