// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GImageInfo.h"
#include "gfx/GImage.h"

// FUNCTION: 0x0090D020
UInt GImageInfo::GetWidth() const
{
    if (TargetWidth)
        return TargetWidth;
    if (pImage)
        return pImage->Width;
    return 0;
}

// FUNCTION: 0x0090D040
UInt GImageInfo::GetHeight() const
{
    if (TargetHeight)
        return TargetHeight;
    if (pImage)
        return pImage->Height;
    return 0;
}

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

// FUNCTION: 0x0090D0B0
GImageInfoBaseImpl::GImageInfoBaseImpl(GTexture *ptexture) : pTexture(ptexture)
{
    if (ptexture)
        ptexture->AddChangeHandler(this);
}

// FUNCTION: 0x0090D100
GImageInfoBaseImpl::~GImageInfoBaseImpl()
{
    if (pTexture)
        pTexture->RemoveChangeHandler(this);
}

// FUNCTION: 0x0090D160
GTexture *GImageInfoBaseImpl::GetTexture(GRenderer *prenderer)
{
    if (pTexture)
        return pTexture;
    pTexture.AdoptPtr(prenderer->CreateTexture());
    if (pTexture)
    {
        if (Recreate(prenderer))
            pTexture->AddChangeHandler(this);
        else
            pTexture = 0;
    }
    return pTexture;
}

// FUNCTION: 0x0090D210
void GImageInfoBaseImpl::OnChange(GRenderer *prenderer, EventType changeType)
{
    if (pTexture && changeType == Event_RendererReleased)
    {
        pTexture->RemoveChangeHandler(this);
        pTexture = 0;
    }
}

// FUNCTION: 0x0090D270
GImageInfo::GImageInfo(GImage *pimage, bool releaseImage) : pImage(pimage)
{
    ReleaseImage = releaseImage;
    TargetWidth = 0;
    TargetHeight = 0;
}

// FUNCTION: 0x0090D2D0 [thunk]:GImageInfo::`vector deleting destructor'

// FUNCTION: 0x0090D2E0
GImageInfo::GImageInfo(GImage *pimage, UInt targetWidth, UInt targetHeight, bool releaseImage) : pImage(pimage)
{
    TargetWidth = targetWidth;
    TargetHeight = targetHeight;
    ReleaseImage = releaseImage;
}

// FUNCTION: 0x0090D340
GImageInfo::GImageInfo(GTexture *ptexture, UInt targetWidth, UInt targetHeight)
    : GImageInfoBaseImpl(ptexture), pImage(), TargetWidth(targetWidth), TargetHeight(targetHeight), ReleaseImage(false)
{
}

// FUNCTION: 0x0090D380
GImageInfo::~GImageInfo()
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

// FUNCTION: 0x0090D440
void GImageInfo::SetTexture(GTexture *ptexture, UInt targetWidth, UInt targetHeight)
{
    TargetWidth = targetWidth;
    TargetHeight = targetHeight;
    SetTexture(ptexture);
}

// FUNCTION: 0x0090D460
GTexture *GImageInfo::GetTexture(GRenderer *prenderer)
{
    if (pTexture)
        return pTexture;
    if (!pImage)
        return pTexture;
    pTexture.AdoptPtr(prenderer->CreateTexture());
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
