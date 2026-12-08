// The original translation unit of the object 0x004D68D0..0x004D7AE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Built with /EHsc like the rest of its object (SynchSafePointerListBase's
// holder functions and the vertex shader pointer's members between these
// functions have unwind frames); CreateDrawResources is throw(), so it destroys
// its strings, shader pointers and stream array with no unwind frame.
#include "PCH/GraphicsPCH.h"
#include "BinkVideo.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/MaterialPixelShader.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "Graphics/Texture2D.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Gff4/FlatFile.h"

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;

ShaderPointer g_binkNoAlphaPixelShader(0);

ShaderPointer g_binkAlphaPixelShader(0);

ShaderPointer g_binkVertexShader(0);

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

D3DDriver::ShaderParameter *s_vsAdjustParam;

int s_alphaPsYplane;

int s_alphaPsCrplane;

int s_alphaPsCbplane;

int s_alphaPsAplane;

D3DDriver::ShaderParameter *s_noAlphaPsAlpha;

int s_noAlphaPsYplane;

int s_noAlphaPsCrplane;

int s_noAlphaPsCbplane;

} // namespace BinkVideo

#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"

// From src/Video/0x004D68D0_BinkVideo_DestroyPlaneTextures.cpp
// FUNCTION: 0x004D68D0
void BinkVideo::DestroyPlaneTextures(Graphics::GraphicsDriver *driver, Graphics::Texture2D **frameBuffers)
{
    Graphics::Texture2D **entries[2];
    entries[0] = frameBuffers;
    entries[1] = frameBuffers + 4;
    for (unsigned i = 0; i < 2; ++i)
    {
        Graphics::Texture2D **p = entries[i];
        if (p[0] != 0)
        {
            driver->DestroyTexture(p[0]);
        }
        if (p[1] != 0)
        {
            driver->DestroyTexture(p[1]);
        }
        if (p[2] != 0)
        {
            driver->DestroyTexture(p[2]);
        }
        if (p[3] != 0)
        {
            driver->DestroyTexture(p[3]);
        }
    }
}

// From src/Video/0x004D6960_BinkVideo_CreatePlaneTextures.cpp
// FUNCTION: 0x004D6960
int BinkVideo::CreatePlaneTextures(Graphics::GraphicsDriver *device, void *frameBuffers)
{
    FrameBuffers *base = static_cast<FrameBuffers *>(frameBuffers);
    frameBuffers = (void *)0;
    if (base->info.TotalFrames > 0)
    {
        Graphics::Texture2D **e = base->textures + 2;
        BINKFRAMEPLANE *f = &base->info.Frames[0][1];
        do
        {
            e[-2] = 0;
            e[0] = 0;
            e[-1] = 0;
            e[1] = 0;
            if (f[-1].Allocate != 0)
            {
                e[-2] = device->CreateTexture2D(base->info.YABufferWidth, base->info.YABufferHeight, 1, 1, 0xc, 1);
            }
            if (f[0].Allocate != 0)
            {
                e[-1] = device->CreateTexture2D(base->info.cRcBBufferWidth, base->info.cRcBBufferHeight, 1, 1, 0xc, 1);
            }
            if (f[1].Allocate != 0)
            {
                e[0] = device->CreateTexture2D(base->info.cRcBBufferWidth, base->info.cRcBBufferHeight, 1, 1, 0xc, 1);
            }
            if (f[2].Allocate != 0)
            {
                e[1] = device->CreateTexture2D(base->info.YABufferWidth, base->info.YABufferHeight, 1, 1, 0xc, 1);
            }
            frameBuffers = (void *)((int)frameBuffers + 1);
            e = e + 4;
            f = f + 4;
        } while ((int)frameBuffers < base->info.TotalFrames);
    }
    return true;
}

// From src/Video/0x004D6A50_BinkVideo_LockPlaneTextures.cpp
// FUNCTION: 0x004D6A50
void BinkVideo::LockPlaneTextures(FrameBuffers *bink)
{
    FrameBuffers *base = bink;
    int cur = base->info.FrameNum;
    Graphics::LockedRect lr;
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 0;
    rc.bottom = 0;
    int i = 0;
    if (0 < base->info.TotalFrames)
    {
        Graphics::Texture2D **e = bink->textures + 2;
        BINKFRAMEPLANE *o = &base->info.Frames[0][0];
        do
        {
            int flags = (i != cur) ? 2 : 0;
            rc.right = e[-2]->GetWidth();
            rc.bottom = e[-2]->GetHeight();
            e[-2]->LockLevel(0, &rc, &lr, flags);
            o[0].Buffer = lr.bits;
            o[0].BufferPitch = lr.pitch;

            rc.right = e[-1]->GetWidth();
            rc.bottom = e[-1]->GetHeight();
            e[-1]->LockLevel(0, &rc, &lr, flags);
            o[1].Buffer = lr.bits;
            o[1].BufferPitch = lr.pitch;

            rc.right = e[0]->GetWidth();
            rc.bottom = e[0]->GetHeight();
            e[0]->LockLevel(0, &rc, &lr, flags);
            o[2].Buffer = lr.bits;
            o[2].BufferPitch = lr.pitch;

            if (e[1] != 0)
            {
                rc.right = e[1]->GetWidth();
                rc.bottom = e[1]->GetHeight();
                e[1]->LockLevel(0, &rc, &lr, flags);
                o[3].Buffer = lr.bits;
                o[3].BufferPitch = lr.pitch;
            }
            ++i;
            e += 4;
            o += 4;
        } while (i < base->info.TotalFrames);
    }
}

// From src/Video/0x004D6BD0_BinkVideo_UnlockPlaneTextures.cpp
// FUNCTION: 0x004D6BD0
void BinkVideo::UnlockPlaneTextures(FrameBuffers *frameBuffers, void *bink)
{
    FrameBuffers *base = frameBuffers;
    int i = 0;
    if (base->info.TotalFrames > 0)
    {
        Graphics::Texture2D **p = frameBuffers->textures + 2;
        BINKFRAMEPLANE *d = &base->info.Frames[0][0];
        do
        {
            p[-2]->UnlockLevel(0);
            d[0].Buffer = 0;
            p[-1]->UnlockLevel(0);
            d[1].Buffer = 0;
            p[0]->UnlockLevel(0);
            d[2].Buffer = 0;
            if (p[1] != 0)
            {
                p[1]->UnlockLevel(0);
                d[3].Buffer = 0;
            }
            i = i + 1;
            p = p + 4;
            d = d + 4;
        } while (i < base->info.TotalFrames);
    }
}

// From src/Video/0x004D6C50_BinkVideo_DrawFrame.cpp
// FUNCTION: 0x004D6C50
void BinkVideo::DrawFrame(Graphics::GraphicsDriver *dev, FrameBuffers *frame, int b, int c, float f1, float f2, float f3,
                          float f4, float f5)
{
    Graphics::Texture2D **planes = frame->textures + (frame->info.FrameNum << 2);

    dev->SetRenderState(0, 0);
    dev->SetRenderState(3, 0);
    dev->SetRenderState(7, 0x17);

    const bool hasAlpha = planes[3] != 0;
    if (hasAlpha)
    {
        dev->SetPixelShader(
            static_cast<Graphics::MaterialPixelShader *>(g_binkAlphaPixelShader.Get())->GetDeviceShader());
        dev->SetShaderParameterScalar(
            static_cast<Graphics::MaterialPixelShader *>(g_binkAlphaPixelShader.Get())->GetDeviceShader(),
            BinkVideo::s_alphaPsAlpha, &f5);
        dev->vfunction72(planes[0], BinkVideo::s_alphaPsYplane);
        dev->vfunction72(planes[1], BinkVideo::s_alphaPsCrplane);
        dev->vfunction72(planes[2], BinkVideo::s_alphaPsCbplane);
        dev->vfunction72(planes[3], BinkVideo::s_alphaPsAplane);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsYplane, 2, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCrplane, 2, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsCbplane, 2, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_alphaPsAplane, 2, 2);
        dev->SetRenderState(0xb, 1);
        dev->SetRenderState(5, 0xc);
        dev->SetRenderState(6, 0xd);
    }
    else
    {
        dev->SetPixelShader(
            static_cast<Graphics::MaterialPixelShader *>(g_binkNoAlphaPixelShader.Get())->GetDeviceShader());
        dev->SetShaderParameterScalar(
            static_cast<Graphics::MaterialPixelShader *>(g_binkNoAlphaPixelShader.Get())->GetDeviceShader(),
            BinkVideo::s_noAlphaPsAlpha, &f5);
        dev->vfunction72(planes[0], BinkVideo::s_noAlphaPsYplane);
        dev->vfunction72(planes[1], BinkVideo::s_noAlphaPsCrplane);
        dev->vfunction72(planes[2], BinkVideo::s_noAlphaPsCbplane);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsYplane, 2, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCrplane, 2, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, 3, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, 4, 7);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, 0, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, 1, 2);
        dev->SetSamplerStateUnchecked(BinkVideo::s_noAlphaPsCbplane, 2, 2);
        if (0.9990000128746033 <= f5)
        {
            dev->SetRenderState(0xb, 0);
        }
        else
        {
            dev->SetRenderState(0xb, 1);
            dev->SetRenderState(5, 0xc);
            dev->SetRenderState(6, 0xd);
        }
    }

    BinkVertex *p = (BinkVertex *)dev->LockBuffer(g_binkQuadVertexBuffer, 0, 0, 1);
    p[0].x = f1;
    p[0].y = f2;
    p[0].z = 0.0f;
    p[0].w = 1.0f;
    p[0].u = 0.0f;
    p[0].v = 0.0f;
    p[1] = p[0];
    p[1].x = (float)b * f3 + f1;
    p[1].u = 1.0f;
    p[2] = p[0];
    p[2].y = (float)c * f4 + f2;
    p[2].v = 1.0f;
    p[3] = p[1];
    p[3].y = p[2].y;
    p[3].v = 1.0f;
    dev->UnlockBuffer(g_binkQuadVertexBuffer);
    dev->DrawBatch(g_binkVertexDeclaration, 1, -1, 0, 0);
}

// From
// src/Core/0x004D7220_Multithreading_SynchSafePointerListBase_RemoveHolder.cpp
// FUNCTION: 0x004D7220
void Multithreading::SynchSafePointerListBase::RemoveHolder(unsigned int id, bool flag)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Multithreading::SynchSafePointer<void> **begin;
    Multithreading::SynchSafePointer<void> **end;
    holders.GetRange(&begin, &end);
    for (Multithreading::SynchSafePointer<void> **p = begin; p < end; ++p)
    {
        if ((unsigned int)*p == id)
        {
            holders.RemoveAt((unsigned int)(p - begin));
            break;
        }
    }
    if (strongCount != 0)
    {
        if (!flag)
        {
            --strongCount;
        }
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

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release
template <> void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release()
{
    Graphics::MaterialVertexShader *t = target;
    if (t != 0)
        t->RemoveHolder((unsigned int)this, weak);
    target = 0;
}

// From
// src/Core/0x004D7360_Multithreading_SynchSafePointerListBase_AddHolder.cpp
// FUNCTION: 0x004D7360
void Multithreading::SynchSafePointerListBase::AddHolder(const void *id, bool flag)
{
    ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    holders.push_back((Multithreading::SynchSafePointer<void> *)id);
    if (strongCount == 0)
    {
        if (flag)
            goto done;
        SynchSafeDeleteQueue::Get()->Remove(this);
    }
    else if (flag)
    {
        goto done;
    }
    ++strongCount;
done:
    lock.Unlock();
}

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template <> Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void *object)
{
    target = static_cast<Graphics::MaterialVertexShader *>(object);
    weak = false;
    if (target != 0)
        target->AddHolder(this, false);
}

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(Graphics::MaterialVertexShader *object)
{
    if (target != object)
    {
        if (target != 0)
            target->RemoveHolder((unsigned int)this, weak);
        target = object;
        weak = false;
        if (object != 0)
            object->AddHolder(this, false);
    }
    return *this;
}

// FUNCTION: 0x004D74A0
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}

// FUNCTION: 0x004D74F0
void BinkVideo::ReleaseDrawResources(Graphics::GraphicsDriver *driver)
{
    g_binkNoAlphaPixelShader = static_cast<Graphics::MaterialShader *>(0);
    g_binkAlphaPixelShader = static_cast<Graphics::MaterialShader *>(0);
    g_binkVertexShader = static_cast<Graphics::MaterialShader *>(0);
    Graphics::GetSubmitDriver()->DestroyBatch(g_binkVertexDeclaration);
    Graphics::GetSubmitDriver()->DestroyStream(g_binkQuadVertexBuffer);
}

// From src/Video/0x004D7540_BinkVideo_CreateDrawResources.cpp
// FUNCTION: 0x004D7540
void BinkVideo::CreateDrawResources(Graphics::GraphicsDriver *device, unsigned int width, unsigned int height) throw()
{
    g_binkTargetWidth = (float)width;
    g_binkTargetHeight = (float)height;
    g_binkQuadVertexBuffer = device->CreateVertexStream(0, 96, 3, 1, false, false);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.resize(1);
    streams[0].byteOffset = 0;
    streams[0].offset = 0;
    streams[0].stride = 24;
    streams[0].stream = g_binkQuadVertexBuffer;
    GraphicsStructures::VertexElement elements[3];
    elements[0].type = 3;
    elements[0].offset = 0;
    elements[0].stream = 0;
    elements[0].usage = 9;
    elements[0].usageIndex = 0;
    elements[1].type = 1;
    elements[1].offset = 16;
    elements[1].stream = 0;
    elements[1].usage = 5;
    elements[1].usageIndex = 0;
    elements[2].stream = -1;
    g_binkVertexDeclaration = device->CreateBatch(&streams, 4, 1, 0, elements, 0);
    g_binkNoAlphaPixelShader = Graphics::MaterialShaderManager::Get()->GetPixelShader(L"binkNoAlpha.psh");
    g_binkAlphaPixelShader = Graphics::MaterialShaderManager::Get()->GetPixelShader(L"binkAlpha.psh");
    g_binkVertexShader = Graphics::MaterialShaderManager::Get()->GetVertexShader(L"bink.vsh");

    Graphics::PixelShader *shader =
        static_cast<Graphics::MaterialPixelShader *>(g_binkNoAlphaPixelShader.Get())->GetDeviceShader();
    s_noAlphaPsYplane = device->vfunction69(shader, "YplaneNPA");
    s_noAlphaPsCrplane = device->vfunction69(shader, "cRplaneNPA");
    s_noAlphaPsCbplane = device->vfunction69(shader, "cBplaneNPA");
    s_noAlphaPsAlpha = device->vfunction70(shader, "AlphaNPA");

    shader = static_cast<Graphics::MaterialPixelShader *>(g_binkAlphaPixelShader.Get())->GetDeviceShader();
    s_alphaPsYplane = device->vfunction69(shader, "Yplane");
    s_alphaPsCrplane = device->vfunction69(shader, "cRplane");
    s_alphaPsCbplane = device->vfunction69(shader, "cBplane");
    s_alphaPsAplane = device->vfunction69(shader, "Aplane");
    s_alphaPsAlpha = device->vfunction70(shader, "Alpha");

    s_vsAdjustParam = device->vfunction70(
        static_cast<Graphics::MaterialVertexShader *>(g_binkVertexShader.Get())->GetDeviceShader(), "AdjustParam");
}

// FUNCTION: 0x00ACED10 `dynamic initializer for 'ECBase::ECDynArray<Renderer::VertexStreamEntry>::s_default''
template <>
Renderer::VertexStreamEntry ECBase::ECDynArray<Renderer::VertexStreamEntry>::s_default = Renderer::VertexStreamEntry();
