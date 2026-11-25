#include "../../include/GImageInfoBaseImpl.h"

// From src/ThirdParty_Scaleform/0x0090D0B0_FUN_0090D0B0.cpp
// FUNCTION: 0x0090D0B0
GImageInfoBaseImpl::GImageInfoBaseImpl(GTexture* ptexture) throw() : pTexture(ptexture)
{
    if (ptexture)
        ptexture->AddChangeHandler(this);
}

// From src/ThirdParty_Scaleform/0x0090D100_FUN_0090D100.cpp
// FUNCTION: 0x0090D100
GImageInfoBaseImpl::~GImageInfoBaseImpl() throw()
{
    if (pTexture)
        pTexture->RemoveChangeHandler(this);
}

// From src/ThirdParty_Scaleform/0x0090D160_FUN_0090D160.cpp
// FUNCTION: 0x0090D160
GTexture* GImageInfoBaseImpl::GetTexture(GRenderer* prenderer)
{
    if (pTexture)
        return pTexture;
    pTexture = *prenderer->CreateTexture();
    if (pTexture) {
        if (Recreate(prenderer))
            pTexture->AddChangeHandler(this);
        else
            pTexture = 0;
    }
    return pTexture;
}

// From src/ThirdParty_Scaleform/0x0090D210_NoOp_8.cpp
// FUNCTION: 0x0090D210
void GImageInfoBaseImpl::OnChange(GRenderer* prenderer, EventType changeType)
{
    if (pTexture && changeType == Event_RendererReleased) {
        pTexture->RemoveChangeHandler(this);
        pTexture = 0;
    }
}

// FUNCTION: 0x0090D0A0 [thunk]:GImageInfoBaseImpl::`vector deleting destructor'
// FUNCTION: 0x009DCF60 GTexture::ChangeHandler::`scalar deleting destructor'
