// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// Built without /EHsc: CreateDrawResources 0x004D7540 destroys its strings,
// shader pointers and stream array with no unwind frame or cookie.
#include "BinkVideo.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialShader.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/Texture2D.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Multithreading/SynchSafePointer.h"
#include "Stub.h"

#include <windows.h>
#include <string.h>

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;
extern ShaderPointer g_binkAlphaPixelShader;
extern ShaderPointer g_binkNoAlphaPixelShader;
extern ShaderPointer g_binkVertexShader;
extern Graphics::VertexRenderStream *g_binkQuadVertexBuffer;
extern Graphics::Batch *g_binkVertexDeclaration;
extern float g_binkTargetWidth;
extern float g_binkTargetHeight;

// out of line in this unit (0x004D7340)
template <> void std::vector<Renderer::VertexStreamEntry>::resize(size_type);

struct BinkVertex
{
    float x, y, z, w, u, v;
};

typedef void(__thiscall *VFn1)(Graphics::GraphicsDriver *, int);
typedef void(__thiscall *VFn3)(Graphics::GraphicsDriver *, int, int, int);

namespace BinkVideo
{
extern int s_alphaPsAlpha;
extern int s_alphaPsYplane;
extern int s_alphaPsCrplane;
extern int s_alphaPsCbplane;
extern int s_alphaPsAplane;
extern int s_noAlphaPsAlpha;
extern int s_noAlphaPsYplane;
extern int s_noAlphaPsCrplane;
extern int s_noAlphaPsCbplane;
} // namespace BinkVideo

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
    unsigned char *base = (unsigned char *)frameBuffers;
    frameBuffers = (void *)0;
    if (*(int *)(base + 0x20) > 0)
    {
        Graphics::Texture2D **e = reinterpret_cast<Graphics::Texture2D **>(base + 8);
        int *f = (int *)(base + 0x44);
        do
        {
            e[-2] = 0;
            e[0] = 0;
            e[-1] = 0;
            e[1] = 0;
            if (f[-3] != 0)
            {
                e[-2] = device->CreateTexture2D(*(int *)(base + 0x24), *(int *)(base + 0x28), 1, 1, 0xc, 1);
            }
            if (f[0] != 0)
            {
                e[-1] = device->CreateTexture2D(*(int *)(base + 0x2c), *(int *)(base + 0x30), 1, 1, 0xc, 1);
            }
            if (f[3] != 0)
            {
                e[0] = device->CreateTexture2D(*(int *)(base + 0x2c), *(int *)(base + 0x30), 1, 1, 0xc, 1);
            }
            if (f[6] != 0)
            {
                e[1] = device->CreateTexture2D(*(int *)(base + 0x24), *(int *)(base + 0x28), 1, 1, 0xc, 1);
            }
            frameBuffers = (void *)((int)frameBuffers + 1);
            e = e + 4;
            f = f + 12;
        } while ((int)frameBuffers < *(int *)(base + 0x20));
    }
    return true;
}

// From src/Video/0x004D6A50_BinkVideo_LockPlaneTextures.cpp
// FUNCTION: 0x004D6A50
void BinkVideo::LockPlaneTextures(void *bink)
{
    unsigned char *base = (unsigned char *)bink;
    int cur = *(int *)(base + 0x34);
    Graphics::LockedRect lr;
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 0;
    rc.bottom = 0;
    int i = 0;
    if (0 < *(int *)(base + 0x20))
    {
        Graphics::Texture2D **e = reinterpret_cast<Graphics::Texture2D **>(base + 8);
        int *o = (int *)(base + 0x40);
        do
        {
            int flags = (i != cur) ? 2 : 0;
            rc.right = e[-2]->GetWidth();
            rc.bottom = e[-2]->GetHeight();
            e[-2]->LockLevel(0, reinterpret_cast<int *>(&rc), &lr, flags);
            o[-1] = (int)lr.bits;
            o[0] = lr.pitch;

            rc.right = e[-1]->GetWidth();
            rc.bottom = e[-1]->GetHeight();
            e[-1]->LockLevel(0, reinterpret_cast<int *>(&rc), &lr, flags);
            o[2] = (int)lr.bits;
            o[3] = lr.pitch;

            rc.right = e[0]->GetWidth();
            rc.bottom = e[0]->GetHeight();
            e[0]->LockLevel(0, reinterpret_cast<int *>(&rc), &lr, flags);
            o[5] = (int)lr.bits;
            o[6] = lr.pitch;

            if (e[1] != 0)
            {
                rc.right = e[1]->GetWidth();
                rc.bottom = e[1]->GetHeight();
                e[1]->LockLevel(0, reinterpret_cast<int *>(&rc), &lr, flags);
                o[8] = (int)lr.bits;
                o[9] = lr.pitch;
            }
            ++i;
            e += 4;
            o += 12;
        } while (i < *(int *)(base + 0x20));
    }
}

// From src/Video/0x004D6BD0_BinkVideo_UnlockPlaneTextures.cpp
// FUNCTION: 0x004D6BD0
void BinkVideo::UnlockPlaneTextures(void *frameBuffers, void *bink)
{
    unsigned char *base = (unsigned char *)frameBuffers;
    int i = 0;
    if (*(int *)(base + 0x20) > 0)
    {
        Graphics::Texture2D **p = reinterpret_cast<Graphics::Texture2D **>(base + 8);
        int *d = (int *)(base + 0x48);
        do
        {
            p[-2]->UnlockLevel(0);
            d[-3] = 0;
            p[-1]->UnlockLevel(0);
            d[0] = 0;
            p[0]->UnlockLevel(0);
            d[3] = 0;
            if (p[1] != 0)
            {
                p[1]->UnlockLevel(0);
                d[6] = 0;
            }
            i = i + 1;
            p = p + 4;
            d = d + 12;
        } while (i < *(int *)(base + 0x20));
    }
}

// From src/Video/0x004D6C50_BinkVideo_DrawFrame.cpp
// FUNCTION: 0x004D6C50
void BinkVideo::DrawFrame(Graphics::GraphicsDriver *dev, void *frame, int b, int c, float f1, float f2, float f3,
                          float f4, float f5)
{
    Graphics::Texture2D **planes =
        reinterpret_cast<Graphics::Texture2D **>(static_cast<char *>(frame) + (static_cast<int *>(frame)[0xd] << 4));

    dev->SetRenderState(0, 0);
    dev->SetRenderState(3, 0);
    dev->SetRenderState(7, 0x17);

    const bool hasAlpha = planes[3] != 0;
    // Cache the driver table before resolving the shader handle, as the
    // executable does.
    void **shaderCalls = *reinterpret_cast<void ***>(dev);
    if (hasAlpha)
    {
        ((VFn1)shaderCalls[0x94 / 4])(
            dev, reinterpret_cast<Stub *>(reinterpret_cast<Stub *>(&g_binkAlphaPixelShader)->GetDword_0x0())
                     ->GetDword_0x34());
        shaderCalls = *reinterpret_cast<void ***>(dev);
        ((VFn3)shaderCalls[0x138 / 4])(
            dev,
            reinterpret_cast<Stub *>(reinterpret_cast<Stub *>(&g_binkAlphaPixelShader)->GetDword_0x0())
                ->GetDword_0x34(),
            BinkVideo::s_alphaPsAlpha, (int)&f5);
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
        ((VFn1)shaderCalls[0x94 / 4])(
            dev, reinterpret_cast<Stub *>(reinterpret_cast<Stub *>(&g_binkNoAlphaPixelShader)->GetDword_0x0())
                     ->GetDword_0x34());
        shaderCalls = *reinterpret_cast<void ***>(dev);
        ((VFn3)shaderCalls[0x138 / 4])(
            dev,
            reinterpret_cast<Stub *>(reinterpret_cast<Stub *>(&g_binkNoAlphaPixelShader)->GetDword_0x0())
                ->GetDword_0x34(),
            BinkVideo::s_noAlphaPsAlpha, (int)&f5);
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
    *reinterpret_cast<unsigned *>(&p[3].x) = *reinterpret_cast<unsigned *>(&p[1].x);
    *reinterpret_cast<unsigned *>(&p[3].y) = *reinterpret_cast<unsigned *>(&p[1].y);
    memcpy(&p[3].z, &p[1].z, 12);
    *reinterpret_cast<unsigned *>(&p[3].v) = *reinterpret_cast<unsigned *>(&p[1].v);
    p[3].y = p[2].y;
    p[3].v = 1.0f;
    dev->UnlockBuffer(g_binkQuadVertexBuffer);
    dev->DrawBatch(g_binkVertexDeclaration, 1, -1, 0, 0);
}

// FUNCTION: 0x004D74F0
void BinkVideo::ReleaseDrawResources()
{
    g_binkNoAlphaPixelShader = static_cast<Graphics::MaterialShader *>(0);
    g_binkAlphaPixelShader = static_cast<Graphics::MaterialShader *>(0);
    g_binkVertexShader = static_cast<Graphics::MaterialShader *>(0);
    Graphics::GetSubmitDriver()->DestroyBatch(g_binkVertexDeclaration);
    Graphics::GetSubmitDriver()->DestroyStream(g_binkQuadVertexBuffer);
}

// From src/Video/0x004D7540_BinkVideo_CreateDrawResources.cpp
// FUNCTION: 0x004D7540
void BinkVideo::CreateDrawResources(Graphics::GraphicsDriver *device, unsigned int width, unsigned int height)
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

    Graphics::ShaderParameterSet *shader =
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

    static int s_vsAdjustParam;
    s_vsAdjustParam = device->vfunction70(
        static_cast<Graphics::MaterialVertexShader *>(g_binkVertexShader.Get())->GetDeviceShader(), "AdjustParam");
}
