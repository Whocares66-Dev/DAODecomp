// The original translation unit of the object 0x004D68D0..0x004D7AE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Built with /EHsc like the rest of its object (SynchSafePointerListBase's
// holder functions and the vertex shader pointer's members between these
// functions have unwind frames); CreateDrawResources is throw(), so it destroys
// its strings, shader pointers and stream array with no unwind frame.
#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "Graphics/PrimitiveType.h"
#include "Graphics/ResourcePool.h"
#include "BinkVideo.h"
#include "Graphics/LockFlags.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/DeviceState.h"
#include "Graphics/MaterialShaderManager.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "Graphics/Texture2D.h"
#include "Graphics/VertexRenderStream.h"
#include "Gff4/FlatFile.h"
#include "Multithreading/ScopedLock.h"
#include "Graphics/MaterialShaderPointer.h"

// FUNCTION: 0x00ACECB0 `dynamic initializer for 'g_binkNoAlphaPixelShader''
// FUNCTION: 0x00AD5820 `dynamic atexit destructor for 'g_binkNoAlphaPixelShader''
Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> g_binkNoAlphaPixelShader(0);

// FUNCTION: 0x00ACECD0 `dynamic initializer for 'g_binkAlphaPixelShader''
// FUNCTION: 0x00AD5830 `dynamic atexit destructor for 'g_binkAlphaPixelShader''
Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> g_binkAlphaPixelShader(0);

// FUNCTION: 0x00ACECF0 `dynamic initializer for 'g_binkVertexShader''
// FUNCTION: 0x00AD5840 `dynamic atexit destructor for 'g_binkVertexShader''
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> g_binkVertexShader(0);

Graphics::VertexRenderStream *g_binkQuadVertexBuffer;

Graphics::Batch *g_binkVertexDeclaration;

float g_binkTargetWidth;

float g_binkTargetHeight;

// out of line in this unit (0x004D7340)
template __declspec(noinline) void std::vector<Renderer::VertexStreamEntry>::resize(size_type);

struct BinkVertex
{
    float x, y, z, w, u, v;
};

namespace BinkVideo
{
D3DDriver::ShaderParameter *s_alphaPsAlpha;

int s_alphaPsYplane;

int s_alphaPsCrplane;

int s_alphaPsCbplane;

int s_alphaPsAplane;

D3DDriver::ShaderParameter *s_noAlphaPsAlpha;

int s_noAlphaPsYplane;

int s_noAlphaPsCrplane;

int s_noAlphaPsCbplane;

} // namespace BinkVideo

// From src/Video/0x004D68D0_BinkVideo_DestroyPlaneTextures.cpp
// FUNCTION: 0x004D68D0
void BinkVideo::DestroyPlaneTextures(Graphics::GraphicsDriver *driver, FrameBuffers *frameBuffers)
{
    FrameTextures *entries[BINKMAXFRAMEBUFFERS] = {&frameBuffers->textures[0], &frameBuffers->textures[1]};
    for (unsigned i = 0; i < BINKMAXFRAMEBUFFERS; ++i)
    {
        FrameTextures &textures = *entries[i];
        if (textures.y != 0)
        {
            driver->DestroyTexture(textures.y);
        }
        if (textures.cr != 0)
        {
            driver->DestroyTexture(textures.cr);
        }
        if (textures.cb != 0)
        {
            driver->DestroyTexture(textures.cb);
        }
        if (textures.alpha != 0)
        {
            driver->DestroyTexture(textures.alpha);
        }
    }
}

// From src/Video/0x004D6960_BinkVideo_CreatePlaneTextures.cpp
// FUNCTION: 0x004D6960
int BinkVideo::CreatePlaneTextures(Graphics::GraphicsDriver *device, FrameBuffers *frameBuffers)
{
    BINKFRAMEBUFFERS &info = frameBuffers->info;
    for (int i = 0; i < info.TotalFrames; ++i)
    {
        FrameTextures &textures = frameBuffers->textures[i];
        textures.y = 0;
        textures.cb = 0;
        textures.cr = 0;
        textures.alpha = 0;
        if (info.Frames[i].YPlane.Allocate != 0)
        {
            textures.y = device->CreateTexture2D(info.YABufferWidth, info.YABufferHeight, 1, Graphics::UsageDynamic,
                                                 Graphics::FormatL8, Graphics::PoolManaged);
        }
        if (info.Frames[i].cRPlane.Allocate != 0)
        {
            textures.cr = device->CreateTexture2D(info.cRcBBufferWidth, info.cRcBBufferHeight, 1,
                                                  Graphics::UsageDynamic, Graphics::FormatL8, Graphics::PoolManaged);
        }
        if (info.Frames[i].cBPlane.Allocate != 0)
        {
            textures.cb = device->CreateTexture2D(info.cRcBBufferWidth, info.cRcBBufferHeight, 1,
                                                  Graphics::UsageDynamic, Graphics::FormatL8, Graphics::PoolManaged);
        }
        if (info.Frames[i].APlane.Allocate != 0)
        {
            textures.alpha = device->CreateTexture2D(info.YABufferWidth, info.YABufferHeight, 1, Graphics::UsageDynamic,
                                                     Graphics::FormatL8, Graphics::PoolManaged);
        }
    }
    return true;
}

// From src/Video/0x004D6A50_BinkVideo_LockPlaneTextures.cpp
// FUNCTION: 0x004D6A50
void BinkVideo::LockPlaneTextures(FrameBuffers *frameBuffers)
{
    const int currentFrame = frameBuffers->info.FrameNum;
    Graphics::LockedRect lr;
    RECT rc = {};
    for (int i = 0; i < frameBuffers->info.TotalFrames; ++i)
    {
        FrameTextures &textures = frameBuffers->textures[i];
        BINKFRAMEPLANESET &planes = frameBuffers->info.Frames[i];
        const unsigned int flags = (i != currentFrame) ? Graphics::LockReadOnly : 0;
        rc.right = textures.y->GetWidth();
        rc.bottom = textures.y->GetHeight();
        textures.y->LockLevel(0, &rc, &lr, flags);
        planes.YPlane.Buffer = lr.pBits;
        planes.YPlane.BufferPitch = lr.Pitch;

        rc.right = textures.cr->GetWidth();
        rc.bottom = textures.cr->GetHeight();
        textures.cr->LockLevel(0, &rc, &lr, flags);
        planes.cRPlane.Buffer = lr.pBits;
        planes.cRPlane.BufferPitch = lr.Pitch;

        rc.right = textures.cb->GetWidth();
        rc.bottom = textures.cb->GetHeight();
        textures.cb->LockLevel(0, &rc, &lr, flags);
        planes.cBPlane.Buffer = lr.pBits;
        planes.cBPlane.BufferPitch = lr.Pitch;

        if (textures.alpha != 0)
        {
            rc.right = textures.alpha->GetWidth();
            rc.bottom = textures.alpha->GetHeight();
            textures.alpha->LockLevel(0, &rc, &lr, flags);
            planes.APlane.Buffer = lr.pBits;
            planes.APlane.BufferPitch = lr.Pitch;
        }
    }
}

// From src/Video/0x004D6BD0_BinkVideo_UnlockPlaneTextures.cpp
// FUNCTION: 0x004D6BD0
void BinkVideo::UnlockPlaneTextures(FrameBuffers *frameBuffers, BINK *bink)
{
    for (int i = 0; i < frameBuffers->info.TotalFrames; ++i)
    {
        FrameTextures &textures = frameBuffers->textures[i];
        BINKFRAMEPLANESET &planes = frameBuffers->info.Frames[i];
        textures.y->UnlockLevel(0);
        planes.YPlane.Buffer = 0;
        textures.cr->UnlockLevel(0);
        planes.cRPlane.Buffer = 0;
        textures.cb->UnlockLevel(0);
        planes.cBPlane.Buffer = 0;
        if (textures.alpha != 0)
        {
            textures.alpha->UnlockLevel(0);
            planes.APlane.Buffer = 0;
        }
    }
}

// From src/Video/0x004D6C50_BinkVideo_DrawFrame.cpp
// FUNCTION: 0x004D6C50
void BinkVideo::DrawFrame(Graphics::GraphicsDriver *dev, FrameBuffers *frame, int width, int height, float x, float y,
                          float scaleX, float scaleY, float alpha)
{
    FrameTextures &textures = frame->textures[frame->info.FrameNum];

    dev->SetRenderState(Graphics::DS_ZENABLE, Graphics::ZBUFFERENABLE_FALSE);
    dev->SetRenderState(Graphics::DS_ZWRITEENABLE, 0);
    dev->SetRenderState(Graphics::DS_CULLMODE, Graphics::CULL_NONE);

    const bool hasAlpha = textures.alpha != 0;
    if (hasAlpha)
    {
        dev->SetPixelShader(g_binkAlphaPixelShader.Get()->GetDeviceShader());
        dev->SetShaderParameterScalar(g_binkAlphaPixelShader.Get()->GetDeviceShader(), BinkVideo::s_alphaPsAlpha,
                                      &alpha);
        dev->vfunction72(textures.y, BinkVideo::s_alphaPsYplane);
        dev->vfunction72(textures.cr, BinkVideo::s_alphaPsCrplane);
        dev->vfunction72(textures.cb, BinkVideo::s_alphaPsCbplane);
        dev->vfunction72(textures.alpha, BinkVideo::s_alphaPsAplane);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        dev->SetRenderState(Graphics::DS_ALPHABLENDENABLE, 1);
        dev->SetRenderState(Graphics::DS_SRCBLEND, Graphics::BLEND_SRCALPHA);
        dev->SetRenderState(Graphics::DS_DESTBLEND, Graphics::BLEND_INVSRCALPHA);
    }
    else
    {
        dev->SetPixelShader(g_binkNoAlphaPixelShader.Get()->GetDeviceShader());
        dev->SetShaderParameterScalar(g_binkNoAlphaPixelShader.Get()->GetDeviceShader(), BinkVideo::s_noAlphaPsAlpha,
                                      &alpha);
        dev->vfunction72(textures.y, BinkVideo::s_noAlphaPsYplane);
        dev->vfunction72(textures.cr, BinkVideo::s_noAlphaPsCrplane);
        dev->vfunction72(textures.cb, BinkVideo::s_noAlphaPsCbplane);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, Graphics::SAMP_MAGFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, Graphics::SAMP_MINFILTER, Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, Graphics::SAMP_MAGFILTER,
                                      Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, Graphics::SAMP_MINFILTER,
                                      Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, Graphics::SAMP_MAGFILTER,
                                      Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, Graphics::SAMP_MINFILTER,
                                      Graphics::TEXFILT_LINEAR);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, Graphics::SAMP_ADDRESSU, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, Graphics::SAMP_ADDRESSV, Graphics::TEXADD_CLAMP);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, Graphics::SAMP_ADDRESSW, Graphics::TEXADD_CLAMP);
        if (0.9990000128746033 <= alpha)
        {
            dev->SetRenderState(Graphics::DS_ALPHABLENDENABLE, 0);
        }
        else
        {
            dev->SetRenderState(Graphics::DS_ALPHABLENDENABLE, 1);
            dev->SetRenderState(Graphics::DS_SRCBLEND, Graphics::BLEND_SRCALPHA);
            dev->SetRenderState(Graphics::DS_DESTBLEND, Graphics::BLEND_INVSRCALPHA);
        }
    }

    BinkVertex *p = static_cast<BinkVertex *>(dev->LockBuffer(g_binkQuadVertexBuffer, 0, 0, Graphics::LockDiscard));
    p[0].x = x;
    p[0].y = y;
    p[0].z = 0.0f;
    p[0].w = 1.0f;
    p[0].u = 0.0f;
    p[0].v = 0.0f;
    p[1] = p[0];
    p[1].x = static_cast<float>(width) * scaleX + x;
    p[1].u = 1.0f;
    p[2] = p[0];
    p[2].y = static_cast<float>(height) * scaleY + y;
    p[2].v = 1.0f;
    p[3] = p[1];
    p[3].y = p[2].y;
    p[3].v = 1.0f;
    dev->UnlockBuffer(g_binkQuadVertexBuffer);
    dev->DrawBatch(g_binkVertexDeclaration, 1, -1, 0, 0);
}

// FUNCTION: 0x004D7220
void Multithreading::SynchSafePointerListBase::RemoveHolder(const void *holder, bool weak)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    SynchSafePointer<void> **begin;
    SynchSafePointer<void> **end;
    holders.GetRange(&begin, &end);
    for (SynchSafePointer<void> **p = begin; p < end; ++p)
    {
        if (*p == holder)
        {
            holders.RemoveAt(p - begin);
            break;
        }
    }
    if (strongCount != 0)
    {
        if (!weak)
            --strongCount;
        if (strongCount == 0)
        {
            lock.Unlock();
            SynchSafeDeleteQueue::Get()->Add(this);
        }
        else
        {
            lock.Unlock();
        }
    }
}

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::~SynchSafePointer

// FUNCTION: 0x004D7360 Multithreading::SynchSafePointerListBase::AddHolder

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=

// FUNCTION: 0x004D74A0 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=

// FUNCTION: 0x004D74F0
void BinkVideo::ReleaseDrawResources(Graphics::GraphicsDriver *driver)
{
    g_binkNoAlphaPixelShader = 0;
    g_binkAlphaPixelShader = 0;
    g_binkVertexShader = 0;
    Graphics::GetSubmitDriver()->DestroyBatch(g_binkVertexDeclaration);
    Graphics::GetSubmitDriver()->DestroyStream(g_binkQuadVertexBuffer);
}

// From src/Video/0x004D7540_BinkVideo_CreateDrawResources.cpp
// FUNCTION: 0x004D7540
void BinkVideo::CreateDrawResources(Graphics::GraphicsDriver *device, unsigned int width, unsigned int height) throw()
{
    static D3DDriver::ShaderParameter *s_vsAdjustParam;
    g_binkTargetWidth = (float)width;
    g_binkTargetHeight = (float)height;
    g_binkQuadVertexBuffer =
        device->CreateVertexStream(0, 96, Graphics::UsageDynamic | Graphics::UsageWriteOnly, 1, false, false);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.resize(1);
    streams[0].byteOffset = 0;
    streams[0].number = 0;
    streams[0].stride = 24;
    streams[0].stream = g_binkQuadVertexBuffer;
    GraphicsStructures::VertexElement elements[3];
    elements[0].type = D3DDECLTYPE_FLOAT4;
    elements[0].offset = 0;
    elements[0].stream = 0;
    elements[0].usage = D3DDECLUSAGE_POSITIONT;
    elements[0].usageIndex = 0;
    elements[1].type = D3DDECLTYPE_FLOAT2;
    elements[1].offset = 16;
    elements[1].stream = 0;
    elements[1].usage = D3DDECLUSAGE_TEXCOORD;
    elements[1].usageIndex = 0;
    elements[2].stream = -1;
    g_binkVertexDeclaration = device->CreateBatch(&streams, 4, Graphics::PrimitiveTriangleStrip, 0, elements, 0);
    g_binkNoAlphaPixelShader = Graphics::MaterialShaderManager::Get()->GetPixelShader(L"binkNoAlpha.psh");
    g_binkAlphaPixelShader = Graphics::MaterialShaderManager::Get()->GetPixelShader(L"binkAlpha.psh");
    g_binkVertexShader = Graphics::MaterialShaderManager::Get()->GetVertexShader(L"bink.vsh");

    Graphics::PixelShader *shader = g_binkNoAlphaPixelShader.Get()->GetDeviceShader();
    s_noAlphaPsYplane = device->vfunction69(shader, "YplaneNPA");
    s_noAlphaPsCrplane = device->vfunction69(shader, "cRplaneNPA");
    s_noAlphaPsCbplane = device->vfunction69(shader, "cBplaneNPA");
    s_noAlphaPsAlpha = device->vfunction70(shader, "AlphaNPA");

    shader = g_binkAlphaPixelShader.Get()->GetDeviceShader();
    s_alphaPsYplane = device->vfunction69(shader, "Yplane");
    s_alphaPsCrplane = device->vfunction69(shader, "cRplane");
    s_alphaPsCbplane = device->vfunction69(shader, "cBplane");
    s_alphaPsAplane = device->vfunction69(shader, "Aplane");
    s_alphaPsAlpha = device->vfunction70(shader, "Alpha");

    s_vsAdjustParam = device->vfunction70(g_binkVertexShader.Get()->GetDeviceShader(), "AdjustParam");
}

// FUNCTION: 0x00ACED10 `dynamic initializer for 'ECBase::ECDynArray<Renderer::VertexStreamEntry>::s_default''
