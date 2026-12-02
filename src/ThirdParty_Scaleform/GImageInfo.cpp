#include "GImageInfo.h"
#include "gfx/GImage.h"

// From src/ThirdParty_Scaleform/0x0090D020_FUN_0090D020.cpp
// FUNCTION: 0x0090D020
UInt GImageInfo::GetWidth() const
{
    if (TargetWidth)
        return TargetWidth;
    if (pImage)
        return pImage->Width;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090D040_FUN_0090D040.cpp
// FUNCTION: 0x0090D040
UInt GImageInfo::GetHeight() const
{
    if (TargetHeight)
        return TargetHeight;
    if (pImage)
        return pImage->Height;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0090D060_FUN_0090D060.cpp
// FUNCTION: 0x0090D060
bool GImageInfo::Recreate(GRenderer *prenderer)
{
    if (pTexture && pImage)
    {
        if (pTexture->InitTexture(pImage, TargetWidth, TargetHeight))
            return true;
    }
    return false;
}

// FUNCTION: 0x0090D0A0 [thunk]:GImageInfoBaseImpl::`vector deleting destructor'

// From src/ThirdParty_Scaleform/0x0090D0B0_FUN_0090D0B0.cpp
// FUNCTION: 0x0090D0B0
GImageInfoBaseImpl::GImageInfoBaseImpl(GTexture *ptexture) throw() : pTexture(ptexture)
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
GTexture *GImageInfoBaseImpl::GetTexture(GRenderer *prenderer)
{
    if (pTexture)
        return pTexture;
    pTexture = *prenderer->CreateTexture();
    if (pTexture)
    {
        if (Recreate(prenderer))
            pTexture->AddChangeHandler(this);
        else
            pTexture = 0;
    }
    return pTexture;
}

// From src/ThirdParty_Scaleform/0x0090D210_NoOp_8.cpp
// FUNCTION: 0x0090D210
void GImageInfoBaseImpl::OnChange(GRenderer *prenderer, EventType changeType)
{
    if (pTexture && changeType == Event_RendererReleased)
    {
        pTexture->RemoveChangeHandler(this);
        pTexture = 0;
    }
}

// From src/ThirdParty_Scaleform/0x0090D270_FUN_0090D270.cpp
// FUNCTION: 0x0090D270
GImageInfo::GImageInfo(GImage *pimage, bool releaseImage) throw() : pImage(pimage)
{
    ReleaseImage = releaseImage;
    TargetWidth = 0;
    TargetHeight = 0;
}

// FUNCTION: 0x0090D2D0 [thunk]:GImageInfo::`vector deleting destructor'

// From src/ThirdParty_Scaleform/0x0090D2E0_FUN_0090D2E0.cpp
// FUNCTION: 0x0090D2E0
GImageInfo::GImageInfo(GImage *pimage, UInt targetWidth, UInt targetHeight, bool releaseImage) throw() : pImage(pimage)
{
    TargetWidth = targetWidth;
    TargetHeight = targetHeight;
    ReleaseImage = releaseImage;
}

// From src/ThirdParty_Scaleform/0x0090D340_GImageInfo_GImageInfo.cpp
// FUNCTION: 0x0090D340
GImageInfo::GImageInfo(GTexture *ptexture, UInt targetWidth, UInt targetHeight)
    : GImageInfoBaseImpl(ptexture), pImage(), TargetWidth(targetWidth), TargetHeight(targetHeight), ReleaseImage(false)
{
}

// From src/ThirdParty_Scaleform/0x0090D380_FUN_0090D380.cpp
// FUNCTION: 0x0090D380
GImageInfo::~GImageInfo() throw()
{
}

// Drops the image and moves the change handler to the new texture.
// FUNCTION: 0x0090D3B0
void GImageInfo::SetTexture(GTexture *ptexture)
{
    if (pTexture == ptexture)
        return;
    pImage = 0;
    if (pTexture)
        pTexture->RemoveChangeHandler(this);
    if (ptexture)
        ptexture->AddChangeHandler(this);
    pTexture = ptexture;
}

// From src/ThirdParty_Scaleform/0x0090D440_GImageInfo_SetTexture.cpp
// FUNCTION: 0x0090D440
void GImageInfo::SetTexture(GTexture *ptexture, UInt targetWidth, UInt targetHeight)
{
    TargetWidth = targetWidth;
    TargetHeight = targetHeight;
    SetTexture(ptexture);
}

// From src/ThirdParty_Scaleform/0x0090D460_FUN_0090D460.cpp
// FUNCTION: 0x0090D460
GTexture *GImageInfo::GetTexture(GRenderer *prenderer)
{
    if (pTexture)
        return pTexture;
    if (!pImage)
        return pTexture;
    pTexture = *prenderer->CreateTexture();
    if (pTexture)
    {
        if (Recreate(prenderer))
            pTexture->AddChangeHandler(this);
        else
            pTexture = 0;
    }
    if (pTexture && ReleaseImage)
        pImage = 0;
    return pTexture;
}

// From src/ThirdParty_Scaleform/0x0090D540_FUN_0090D540.cpp
// FUNCTION: 0x0090D540
void GImageInfo::OnChange(GRenderer *prenderer, EventType changeType)
{
    GImageInfoBaseImpl::OnChange(prenderer, changeType);
    if (pTexture && changeType == Event_DataLost && !pImage)
    {
        pTexture->RemoveChangeHandler(this);
        pTexture = 0;
    }
}

// FUNCTION: 0x009DCF60 GTexture::ChangeHandler::`scalar deleting destructor'
