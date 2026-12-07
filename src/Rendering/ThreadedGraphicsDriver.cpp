// The original translation unit of the object 0x00A21F10..0x00A23F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/ThreadedGraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "ECBase/ECString.h"
#include "Graphics/Texture2D.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "CSCommandHandler.h"
#include <string.h>
#pragma function(memcpy)

namespace Multithreading
{
unsigned int GetCurrentThreadId();

}

Eclipse::IGraphicsInternal *g_graphics;

// From
// src/Rendering/0x00A21F10_Renderer_ThreadedGraphicsDriver_CreateSwapChain.cpp
// FUNCTION: 0x00A21F10
Graphics::SwapChain * ::Renderer::ThreadedGraphicsDriver::CreateSwapChain(HWND__ *hwnd, int p2, int p3, bool p4, int p5,
                                                                          bool p6)
{
    return wrappedDriver->CreateSwapChain(hwnd, p2, p3, p4, p5, p6);
}

// From
// src/Rendering/0x00A21F20_Renderer_ThreadedGraphicsDriver_CreateDefaultSwapChain.cpp
// FUNCTION: 0x00A21F20
Graphics::SwapChain * ::Renderer::ThreadedGraphicsDriver::CreateDefaultSwapChain(bool p)
{
    return wrappedDriver->CreateDefaultSwapChain(p);
}

// From
// src/Rendering/0x00A21F30_Renderer_ThreadedGraphicsDriver_CreateViewport.cpp
// FUNCTION: 0x00A21F30
Graphics::IViewport * ::Renderer::ThreadedGraphicsDriver::CreateViewport()
{
    return wrappedDriver->CreateViewport();
}

// From
// src/Rendering/0x00A21F40_Renderer_ThreadedGraphicsDriver_CreateVertexStream.cpp
// FUNCTION: 0x00A21F40
Graphics::VertexRenderStream * ::Renderer::ThreadedGraphicsDriver::CreateVertexStream(void *a1, unsigned int a2,
                                                                                      unsigned int a3, int a4, bool a5,
                                                                                      bool a6)
{
    return wrappedDriver->CreateVertexStream(a1, a2, a3, a4, a5, a6);
}

// From
// src/Rendering/0x00A21F50_Renderer_ThreadedGraphicsDriver_CreateIndexStream.cpp
// FUNCTION: 0x00A21F50
Graphics::IndexRenderStream * ::Renderer::ThreadedGraphicsDriver::CreateIndexStream(const void *a1, unsigned int a2,
                                                                                    unsigned int a3, unsigned int a4)
{
    return wrappedDriver->CreateIndexStream(a1, a2, a3, a4);
}

// From
// src/Rendering/0x00A21F60_Renderer_ThreadedGraphicsDriver_CreateIndexedBatch.cpp
// FUNCTION: 0x00A21F60
Graphics::Batch * ::Renderer::ThreadedGraphicsDriver::CreateIndexedBatch(
    Graphics::RenderStream *a1, ECBase::ECDynArray<::Renderer::VertexStreamEntry> *a2, unsigned int a3,
    unsigned int a4, int a5, int a6, int a7, GraphicsStructures::VertexElement *a8, int a9, int a10, bool a11)
{
    return wrappedDriver->CreateIndexedBatch(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

// From src/Rendering/0x00A21F70_Renderer_ThreadedGraphicsDriver_CreateBatch.cpp
// FUNCTION: 0x00A21F70
Graphics::Batch * ::Renderer::ThreadedGraphicsDriver::CreateBatch(ECBase::ECDynArray<::Renderer::VertexStreamEntry> *a1,
                                                                  unsigned int a2, unsigned int a3, unsigned int a4,
                                                                  GraphicsStructures::VertexElement *a5, int a6)
{
    return wrappedDriver->CreateBatch(a1, a2, a3, a4, a5, a6);
}

// From
// src/Rendering/0x00A21F80_Renderer_ThreadedGraphicsDriver_CreateBatchWithPrimitive.cpp
// FUNCTION: 0x00A21F80
Graphics::Batch * ::Renderer::ThreadedGraphicsDriver::CreateBatchWithPrimitive(
    ECBase::ECDynArray<::Renderer::VertexStreamEntry> *a1, int a2, int a3, int a4, int a5,
    GraphicsStructures::VertexElement *a6, int a7)
{
    return wrappedDriver->CreateBatchWithPrimitive(a1, a2, a3, a4, a5, a6, a7);
}

// FUNCTION: 0x00A21F90
int CSCommandHandler::AppearStart(Command *, CCObject *)
{
    return 0;
}

// From
// src/Rendering/0x00A21FA0_Renderer_ThreadedGraphicsDriver_CreatePixelShaderFromBytecode.cpp
// FUNCTION: 0x00A21FA0
Graphics::PixelShader * ::Renderer::ThreadedGraphicsDriver::CreatePixelShaderFromBytecode(void *bytecode)
{
    return wrappedDriver->CreatePixelShaderFromBytecode(bytecode);
}

// From
// src/Rendering/0x00A21FB0_Renderer_ThreadedGraphicsDriver_CreatePixelShaderFromSource.cpp
// FUNCTION: 0x00A21FB0
Graphics::PixelShader * ::Renderer::ThreadedGraphicsDriver::CreatePixelShaderFromSource(const ECBase::ECString &a,
                                                                                        const ECBase::ECString &b,
                                                                                        const ECBase::ECString &c)
{
    return wrappedDriver->CreatePixelShaderFromSource(a, b, c);
}

// From
// src/Rendering/0x00A21FC0_Renderer_ThreadedGraphicsDriver_CreateVertexShaderFromBytecode.cpp
// FUNCTION: 0x00A21FC0
Graphics::VertexShader * ::Renderer::ThreadedGraphicsDriver::CreateVertexShaderFromBytecode(void *bytecode)
{
    return wrappedDriver->CreateVertexShaderFromBytecode(bytecode);
}

// From
// src/Rendering/0x00A21FD0_Renderer_ThreadedGraphicsDriver_CreateVertexShaderFromSource.cpp
// FUNCTION: 0x00A21FD0
Graphics::VertexShader * ::Renderer::ThreadedGraphicsDriver::CreateVertexShaderFromSource(const ECBase::ECString &a,
                                                                                          const ECBase::ECString &b,
                                                                                          const ECBase::ECString &c)
{
    return wrappedDriver->CreateVertexShaderFromSource(a, b, c);
}

// From
// src/Rendering/0x00A21FE0_Renderer_ThreadedGraphicsDriver_CreateTexture2D.cpp
// FUNCTION: 0x00A21FE0
Graphics::Texture2D * ::Renderer::ThreadedGraphicsDriver::CreateTexture2D(int width, int height, int levels,
                                                                          unsigned int usageMask, int formatIndex,
                                                                          int type)
{
    return wrappedDriver->CreateTexture2D(width, height, levels, usageMask, formatIndex, type);
}

// From
// src/Rendering/0x00A21FF0_Renderer_ThreadedGraphicsDriver_SetTextureLoadSize.cpp
// FUNCTION: 0x00A21FF0
void ::Renderer::ThreadedGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    wrappedDriver->SetTextureLoadSize(width, height);
}

// From
// src/Rendering/0x00A22000_Renderer_ThreadedGraphicsDriver_CreateTextureFromMemory.cpp
// FUNCTION: 0x00A22000
Graphics::Texture2D * ::Renderer::ThreadedGraphicsDriver::CreateTextureFromMemory(const void *data, unsigned int size)
{
    return wrappedDriver->CreateTextureFromMemory(data, size);
}

// From
// src/Rendering/0x00A22010_Renderer_ThreadedGraphicsDriver_CreateVolumeTextureFromMemory.cpp
// FUNCTION: 0x00A22010
Graphics::TextureVolume * ::Renderer::ThreadedGraphicsDriver::CreateVolumeTextureFromMemory(
    unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, int a6, const void *a7,
    unsigned int a8)
{
    return wrappedDriver->CreateVolumeTextureFromMemory(a1, a2, a3, a4, a5, a6, a7, a8);
}

// From
// src/Rendering/0x00A22020_Renderer_ThreadedGraphicsDriver_CreateTextureCubeMap.cpp
// FUNCTION: 0x00A22020
Graphics::TextureCubeMap * ::Renderer::ThreadedGraphicsDriver::CreateTextureCubeMap(unsigned int a1, unsigned int a2,
                                                                                    unsigned int a3, unsigned int a4,
                                                                                    unsigned int a5)
{
    return wrappedDriver->CreateTextureCubeMap(a1, a2, a3, a4, a5);
}

// From
// src/Rendering/0x00A22030_Renderer_ThreadedGraphicsDriver_CreateVolumeTexture.cpp
// FUNCTION: 0x00A22030
Graphics::TextureVolume * ::Renderer::ThreadedGraphicsDriver::CreateVolumeTexture(
    unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usage, int format)
{
    return wrappedDriver->CreateVolumeTexture(width, height, depth, levels, usage, format);
}

// From
// src/Rendering/0x00A22040_Renderer_ThreadedGraphicsDriver_GetDisplaySettings.cpp
// FUNCTION: 0x00A22040
DisplaySettings Renderer::ThreadedGraphicsDriver::GetDisplaySettings()
{
    return wrappedDriver->GetDisplaySettings();
}

// From src/Rendering/0x00A22060_Renderer_ThreadedGraphicsDriver_vfunction7.cpp
// FUNCTION: 0x00A22060
HWND__ * ::Renderer::ThreadedGraphicsDriver::GetWindowHandle()
{
    return wrappedDriver->GetWindowHandle();
}

// From
// src/Rendering/0x00A22070_Renderer_ThreadedGraphicsDriver_CreateFontGlyphBatch.cpp
// FUNCTION: 0x00A22070
GraphicsStructures::FontGlyphBatch * ::Renderer::ThreadedGraphicsDriver::CreateFontGlyphBatch(
    const ECBase::ECString *name, int sizeA, int sizeB, int flags)
{
    return wrappedDriver->CreateFontGlyphBatch(name, sizeA, sizeB, flags);
}

// From src/Rendering/0x00A22080_Renderer_ThreadedGraphicsDriver_PackColor.cpp
// FUNCTION: 0x00A22080
unsigned int ::Renderer::ThreadedGraphicsDriver::PackColor(const float *color)
{
    return wrappedDriver->PackColor(color);
}

// From
// src/Rendering/0x00A22090_Renderer_ThreadedGraphicsDriver_GetClearColor.cpp
// FUNCTION: 0x00A22090
void ::Renderer::ThreadedGraphicsDriver::GetClearColor(float *r, float *g, float *b, float *a)
{
    wrappedDriver->GetClearColor(r, g, b, a);
}

// From src/Rendering/0x00A220A0_Renderer_ThreadedGraphicsDriver_IsInScene.cpp
// FUNCTION: 0x00A220A0
bool ::Renderer::ThreadedGraphicsDriver::IsInScene()
{
    int n = commandRing->pendingCommands;
    return (n > 0) ? (n > 0) : false;
}

// From
// src/Rendering/0x00A220C0_Renderer_ThreadedGraphicsDriver_DrawBatchRange.cpp
// FUNCTION: 0x00A220C0
void ::Renderer::ThreadedGraphicsDriver::DrawBatchRange(Graphics::Batch *a0, int a1, int a2, int a3, int a4, int a5,
                                                        int a6)
{
}

// From
// src/Rendering/0x00A220D0_Renderer_ThreadedGraphicsDriver_DrawBatchIndexedRange.cpp
// FUNCTION: 0x00A220D0
void ::Renderer::ThreadedGraphicsDriver::DrawBatchIndexedRange(int a0, int a1, int a2, int a3, int a4, int a5, int a6,
                                                               int a7, int a8, int a9)
{
}

// From
// src/Rendering/0x00A220E0_Renderer_ThreadedGraphicsDriver_SetSamplerStateUnchecked.cpp
// FUNCTION: 0x00A220E0
void ::Renderer::ThreadedGraphicsDriver::SetSamplerStateUnchecked(int sampler, int state, int value)
{
    if (sampler != 0)
    {
        SetSamplerState(sampler, state, value);
    }
}

// From src/Rendering/0x00A22110_Renderer_ThreadedGraphicsDriver_vfunction42.cpp
// FUNCTION: 0x00A22110
Graphics::GraphicsCapabilitiesDriver * ::Renderer::ThreadedGraphicsDriver::GetCapabilities()
{
    return wrappedDriver->GetCapabilities();
}

// From
// src/Rendering/0x00A22120_Renderer_ThreadedGraphicsDriver_CreateBackBufferRenderTarget.cpp
// FUNCTION: 0x00A22120
Graphics::RenderTarget * ::Renderer::ThreadedGraphicsDriver::CreateBackBufferRenderTarget(int backBufferIndex, int a2)
{
    return wrappedDriver->CreateBackBufferRenderTarget(backBufferIndex, a2);
}

// From
// src/Rendering/0x00A22130_Renderer_ThreadedGraphicsDriver_CreateTextureRenderTarget.cpp
// FUNCTION: 0x00A22130
Graphics::RenderTarget * ::Renderer::ThreadedGraphicsDriver::CreateTextureRenderTarget(void *a1, int a2, int a3)
{
    return wrappedDriver->CreateTextureRenderTarget(a1, a2, a3);
}

// From src/Rendering/0x00A22140_Renderer_ThreadedGraphicsDriver_vfunction72.cpp
// FUNCTION: 0x00A22140
void ::Renderer::ThreadedGraphicsDriver::vfunction72(void *texture, int sampler)
{
    SetTexture(texture, sampler);
}

// From src/Rendering/0x00A22150_Renderer_ThreadedGraphicsDriver_vfunction69.cpp
// FUNCTION: 0x00A22150
int ::Renderer::ThreadedGraphicsDriver::vfunction69(
    Graphics::PixelShader *shader, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    return wrappedDriver->vfunction69(shader, name);
}

// From src/Rendering/0x00A22160_Renderer_ThreadedGraphicsDriver_vfunction70.cpp
// FUNCTION: 0x00A22160
D3DDriver::ShaderParameter *::Renderer::ThreadedGraphicsDriver::vfunction70(
    Graphics::Shader *shader, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    return wrappedDriver->vfunction70(shader, name);
}

// From src/Rendering/0x00A22170_Renderer_ThreadedGraphicsDriver_vfunction91.cpp
// FUNCTION: 0x00A22170
void ::Renderer::ThreadedGraphicsDriver::vfunction91(Graphics::Texture2D *texture, int level, int *rect,
                                                     Graphics::LockedRect *locked, int)
{
    texture->LockMutex();
    texture->GetDynamicData(level, rect, locked);
}

// From
// src/Rendering/0x00A221A0_Renderer_ThreadedGraphicsDriver_SetMaxAnisotropy.cpp
// FUNCTION: 0x00A221A0
void ::Renderer::ThreadedGraphicsDriver::SetMaxAnisotropy(int value)
{
    if (wrappedDriver)
    {
        wrappedDriver->SetMaxAnisotropy(value);
    }
}

// From
// src/Rendering/0x00A221C0_Renderer_ThreadedGraphicsDriver_GetMaxAnisotropy.cpp
// FUNCTION: 0x00A221C0
int ::Renderer::ThreadedGraphicsDriver::GetMaxAnisotropy()
{
    if (wrappedDriver != 0)
    {
        return wrappedDriver->GetMaxAnisotropy();
    }
    return 1;
}

// FUNCTION: 0x00A221E0
::Renderer::ThreadedGraphicsDriver::ThreadedGraphicsDriver(Graphics::GraphicsDriver *driver)
{
    wrappedDriver = driver;
    GraphicsCommandRing *ring = new GraphicsCommandRing;
    if (ring != 0)
    {
        ring->writeCursor = ring;
        ring->readCursor = ring;
        ring->bufferEnd = ring->commandBuffer + sizeof(ring->commandBuffer);
        ring->freeBytes = 0x600000;
        ring->pendingCommands = 0;
    }
    else
    {
        ring = 0;
    }
    commandRing = ring;
}

// From src/Rendering/0x00A22280_Renderer_ThreadedGraphicsDriver_vfunction8.cpp
// FUNCTION: 0x00A22280
void ::Renderer::ThreadedGraphicsDriver::vfunction8()
{
    wrappedDriver->vfunction8();
}

// From src/Rendering/0x00A22290_Renderer_ThreadedGraphicsDriver_vfunction9.cpp
// FUNCTION: 0x00A22290
void ::Renderer::ThreadedGraphicsDriver::vfunction9()
{
    wrappedDriver->vfunction9();
}

// From
// src/Rendering/0x00A222B0_Renderer_ThreadedGraphicsDriver_GetUmbraRenderer.cpp
// FUNCTION: 0x00A222B0
void * ::Renderer::ThreadedGraphicsDriver::GetUmbraRenderer()
{
    return wrappedDriver->GetUmbraRenderer();
}

// From
// src/Rendering/0x00A222C0_Renderer_ThreadedGraphicsDriver_DestroyUmbraRenderer.cpp
// FUNCTION: 0x00A222C0
void ::Renderer::ThreadedGraphicsDriver::DestroyUmbraRenderer(void *renderer)
{
    wrappedDriver->DestroyUmbraRenderer(renderer);
}

// From
// src/Rendering/0x00A222D0_Renderer_ThreadedGraphicsDriver_ThreadedGraphicsDriver.cpp
// FUNCTION: 0x00A222D0
::Renderer::ThreadedGraphicsDriver::~ThreadedGraphicsDriver() throw()
{
    if (commandRing != 0)
    {
        ::operator delete(commandRing);
    }
    commandRing = 0;
}

// From src/Rendering/0x00A22300_Renderer_ThreadedGraphicsDriver_GetDevice.cpp
// FUNCTION: 0x00A22300
void * ::Renderer::ThreadedGraphicsDriver::GetDevice()
{
    return wrappedDriver->GetDevice();
}

// From
// src/Rendering/0x00A22310_Renderer_ThreadedGraphicsDriver_DestroySwapChain.cpp
// FUNCTION: 0x00A22310
void ::Renderer::ThreadedGraphicsDriver::DestroySwapChain(Graphics::SwapChain *swapChain)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroySwapChain(swapChain);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x19;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = swapChain;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A223A0_Renderer_ThreadedGraphicsDriver_DestroyViewport.cpp
// FUNCTION: 0x00A223A0
void ::Renderer::ThreadedGraphicsDriver::DestroyViewport(Graphics::IViewport *viewport)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyViewport(viewport);
        return;
    }
    GraphicsCommandRing *r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int *)r->writeCursor = 0x1a;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(void **)r->writeCursor = viewport;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((long volatile *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22430_Renderer_ThreadedGraphicsDriver_DestroyStream.cpp
// FUNCTION: 0x00A22430
void ::Renderer::ThreadedGraphicsDriver::DestroyStream(Graphics::RenderStream *stream)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyStream(stream);
        return;
    }
    GraphicsCommandRing *r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int *)r->writeCursor = 0x1b;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(void **)r->writeCursor = stream;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A224C0_Renderer_ThreadedGraphicsDriver_DestroyBatch.cpp
// FUNCTION: 0x00A224C0
void ::Renderer::ThreadedGraphicsDriver::DestroyBatch(Graphics::Batch *batch)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId)
    {
        wrappedDriver->DestroyBatch(batch);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x1c;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = batch;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22550_Renderer_ThreadedGraphicsDriver_DestroyShader.cpp
// FUNCTION: 0x00A22550
void ::Renderer::ThreadedGraphicsDriver::DestroyShader(Graphics::Shader *shader)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId)
    {
        wrappedDriver->DestroyShader(shader);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x1d;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = shader;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A225E0_Renderer_ThreadedGraphicsDriver_DestroyTexture.cpp
// FUNCTION: 0x00A225E0
void ::Renderer::ThreadedGraphicsDriver::DestroyTexture(void *texture)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyTexture(texture);
        return;
    }
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes + -8;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes + -8;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0x1e;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = texture;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22670_Renderer_ThreadedGraphicsDriver_DestroyRenderTarget.cpp
// FUNCTION: 0x00A22670
void ::Renderer::ThreadedGraphicsDriver::DestroyRenderTarget(Graphics::RenderTarget *renderTarget)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId)
    {
        wrappedDriver->DestroyRenderTarget(renderTarget);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x1f;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = renderTarget;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22700_Renderer_ThreadedGraphicsDriver_DestroyFontGlyphBatch.cpp
// FUNCTION: 0x00A22700
void ::Renderer::ThreadedGraphicsDriver::DestroyFontGlyphBatch(GraphicsStructures::FontGlyphBatch *batch)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId)
    {
        wrappedDriver->DestroyFontGlyphBatch(batch);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x20;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = batch;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22790_Renderer_ThreadedGraphicsDriver_Clear.cpp
// FUNCTION: 0x00A22790
void ::Renderer::ThreadedGraphicsDriver::Clear(unsigned int flags)
{
    GraphicsCommandRing *r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int *)r->writeCursor = 3;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int *)r->writeCursor = flags;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((volatile LONG *)&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22800_Renderer_ThreadedGraphicsDriver_BeginScene.cpp
// FUNCTION: 0x00A22800
void ::Renderer::ThreadedGraphicsDriver::BeginScene()
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes - 4;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 4;
    }
    ring = commandRing;
    *static_cast<int *>(ring->writeCursor) = 0;
    ring->writeCursor = static_cast<int *>(ring->writeCursor) + 1;
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&commandRing->pendingCommands));
}

// From src/Rendering/0x00A22860_Renderer_ThreadedGraphicsDriver_EndScene.cpp
// FUNCTION: 0x00A22860
void ::Renderer::ThreadedGraphicsDriver::EndScene()
{
    GraphicsCommandRing *r = commandRing;
    r->freeBytes = r->freeBytes - 4;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 4;
    }
    r = commandRing;
    *(int *)r->writeCursor = 1;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From src/Rendering/0x00A228C0_Renderer_ThreadedGraphicsDriver_Present.cpp
// FUNCTION: 0x00A228C0
bool ::Renderer::ThreadedGraphicsDriver::Present()
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes + -4;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes + -4;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 2;
    ring->writeCursor = (int *)ring->writeCursor + 1;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
    return true;
}

// From
// src/Rendering/0x00A22920_Renderer_ThreadedGraphicsDriver_SetClearColor.cpp
// FUNCTION: 0x00A22920
void ::Renderer::ThreadedGraphicsDriver::SetClearColor(float r, float g, float b, float a)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->SetClearColor(r, g, b, a);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes += -0x14;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes += -0x14;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0x13;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = r;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = g;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = b;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = a;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22A20_Renderer_ThreadedGraphicsDriver_SetClearDepth.cpp
// FUNCTION: 0x00A22A20
void ::Renderer::ThreadedGraphicsDriver::SetClearDepth(float z)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId)
    {
        wrappedDriver->SetClearDepth(z);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x14;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = z;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22AB0_Renderer_ThreadedGraphicsDriver_SetClearStencil.cpp
// FUNCTION: 0x00A22AB0
void ::Renderer::ThreadedGraphicsDriver::SetClearStencil(unsigned int stencil)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->SetClearStencil(stencil);
        return;
    }
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x15;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = stencil;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22B40_Renderer_ThreadedGraphicsDriver_SetScissorRect.cpp
// FUNCTION: 0x00A22B40
void ::Renderer::ThreadedGraphicsDriver::SetScissorRect(const tagRECT *rect)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 0x14;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x14;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 4;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect->left;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect->top;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect->right;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect->bottom;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22BF0_Renderer_ThreadedGraphicsDriver_DrawBatch.cpp
// FUNCTION: 0x00A22BF0
void ::Renderer::ThreadedGraphicsDriver::DrawBatch(Graphics::Batch *batchp, int p2, int p3, int p4, int p5)
{
    Graphics::Batch *batch = batchp;
    unsigned flags = batch->GetFlags();
    GraphicsCommandRing *r = commandRing;
    if (flags & 0x10)
    {
        if (batch->indexed)
        {
            r->freeBytes = r->freeBytes + -0x2c;
            if (r->freeBytes <= 0)
            {
                g_graphics->WaitForRenderThread();
                r->freeBytes = r->freeBytes + -0x2c;
            }
            r = commandRing;
            *(int *)r->writeCursor = 0x23;
            r->writeCursor = (char *)r->writeCursor + 4;
            r = commandRing;
            *(void **)r->writeCursor = batch;
            r->writeCursor = (char *)r->writeCursor + 4;
            r = commandRing;
            *(int *)r->writeCursor = p4;
            r->writeCursor = (char *)r->writeCursor + 4;
            r = commandRing;
            *(int *)r->writeCursor = p5;
            r->writeCursor = (char *)r->writeCursor + 4;
            int uVar4 = batch->GetParam();
            r = commandRing;
            *(int *)r->writeCursor = uVar4;
            r->writeCursor = (char *)r->writeCursor + 4;
            uVar4 = batch->GetResourceContext();
            r = commandRing;
            *(int *)r->writeCursor = uVar4;
            r->writeCursor = (char *)r->writeCursor + 4;
            uVar4 = batch->GetVertexCount();
            r = commandRing;
            *(int *)r->writeCursor = uVar4;
            r->writeCursor = (char *)r->writeCursor + 4;
            int v = batch->GetStartIndex();
            r = commandRing;
            *(int *)r->writeCursor = v;
            r->writeCursor = (char *)r->writeCursor + 4;
            uVar4 = batch->GetPrimitiveCount();
            r = commandRing;
            *(int *)r->writeCursor = uVar4;
            r->writeCursor = (char *)r->writeCursor + 4;
            r = commandRing;
            *(int *)r->writeCursor = p2;
            r->writeCursor = (char *)r->writeCursor + 4;
            r = commandRing;
            *(int *)r->writeCursor = p3;
            r->writeCursor = (char *)r->writeCursor + 4;
            InterlockedIncrement((volatile LONG *)&commandRing->pendingCommands);
            return;
        }
        r->freeBytes = r->freeBytes + -0x20;
        if (r->freeBytes <= 0)
        {
            g_graphics->WaitForRenderThread();
            r->freeBytes = r->freeBytes + -0x20;
        }
        r = commandRing;
        *(int *)r->writeCursor = 0x12;
        r->writeCursor = (char *)r->writeCursor + 4;
        r = commandRing;
        *(void **)r->writeCursor = batch;
        r->writeCursor = (char *)r->writeCursor + 4;
        r = commandRing;
        *(int *)r->writeCursor = p4;
        r->writeCursor = (char *)r->writeCursor + 4;
        r = commandRing;
        *(int *)r->writeCursor = p5;
        r->writeCursor = (char *)r->writeCursor + 4;
        int v = batch->GetParam();
        r = commandRing;
        *(int *)r->writeCursor = v;
        r->writeCursor = (char *)r->writeCursor + 4;
        int uVar4 = batch->GetPrimitiveCount();
        r = commandRing;
        *(int *)r->writeCursor = uVar4;
        r->writeCursor = (char *)r->writeCursor + 4;
        r = commandRing;
        *(int *)r->writeCursor = p2;
        r->writeCursor = (char *)r->writeCursor + 4;
        r = commandRing;
        *(int *)r->writeCursor = p3;
        r->writeCursor = (char *)r->writeCursor + 4;
        InterlockedIncrement((volatile LONG *)&commandRing->pendingCommands);
        return;
    }
    r->freeBytes = r->freeBytes + -0x18;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes + -0x18;
    }
    r = commandRing;
    *(int *)r->writeCursor = 0x11;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(void **)r->writeCursor = batch;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = p4;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = p5;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = p2;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = p3;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((volatile LONG *)&commandRing->pendingCommands);
}

// FUNCTION: 0x00A22E60
void *Renderer::ThreadedGraphicsDriver::LockBuffer(Graphics::RenderStream *buffer, unsigned int offset,
                                                   unsigned int size, unsigned int flags)
{
    D3DDriver::D3DVertexStreamDriver *stream = static_cast<D3DDriver::D3DVertexStreamDriver *>(buffer);
    stream->t.b = offset;
    stream->t.c = flags;
    char *r;
    switch (flags & 2)
    {
    case 0:
        stream->t.a = size;
        r = static_cast<char *>(stream->GetShadowCopy());
        break;
    default:
        stream->t.a = size;
        r = static_cast<char *>(stream->GetShadowCopy());
        break;
    }
    return r + offset;
}

// From
// src/Rendering/0x00A22F80_Renderer_ThreadedGraphicsDriver_SetPixelShader.cpp
// FUNCTION: 0x00A22EA0
void ::Renderer::ThreadedGraphicsDriver::UnlockBuffer(Graphics::RenderStream *buffer)
{
    D3DDriver::D3DVertexStream *stream = static_cast<D3DDriver::D3DVertexStream *>(buffer);
    if ((stream->t.c & 2) != 0)
    {
        stream->t.c = 0;
        stream->t.b = 0;
        stream->t.a = 0;
        return;
    }
    int v = stream->t.a;
    if (v == 0)
    {
        v = stream->GetBufferSize();
    }
    GraphicsCommandRing *r = commandRing;
    r->freeBytes = r->freeBytes - 0x14;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 0x14;
    }
    r = commandRing;
    *static_cast<unsigned int *>(r->writeCursor) = 0x26;
    r->writeCursor = static_cast<unsigned int *>(r->writeCursor) + 1;
    r = commandRing;
    *(void **)r->writeCursor = buffer;
    r->writeCursor = static_cast<unsigned int *>(r->writeCursor) + 1;
    r = commandRing;
    *(int *)r->writeCursor = stream->t.b;
    r->writeCursor = static_cast<unsigned int *>(r->writeCursor) + 1;
    r = commandRing;
    *(int *)r->writeCursor = v;
    r->writeCursor = static_cast<unsigned int *>(r->writeCursor) + 1;
    r = commandRing;
    *(int *)r->writeCursor = stream->t.c;
    r->writeCursor = static_cast<unsigned int *>(r->writeCursor) + 1;
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&commandRing->pendingCommands));
}

// FUNCTION: 0x00A22F80
void ::Renderer::ThreadedGraphicsDriver::SetPixelShader(Graphics::Shader *shader)
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes - 8;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0xc;
    ring->writeCursor = (unsigned int *)ring->writeCursor + 1;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = (unsigned int)shader;
    ring->writeCursor = (unsigned int *)ring->writeCursor + 1;
    InterlockedIncrement((volatile LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22FF0_Renderer_ThreadedGraphicsDriver_SetVertexShader.cpp
// FUNCTION: 0x00A22FF0
void ::Renderer::ThreadedGraphicsDriver::SetVertexShader(Graphics::Shader *shader)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes + -8;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes + -8;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0xb;
    ring->writeCursor = (void **)((int)ring->writeCursor + 4);
    ring = commandRing;
    *(void **)ring->writeCursor = shader;
    ring->writeCursor = (void **)((int)ring->writeCursor + 4);
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23060_Renderer_ThreadedGraphicsDriver_SetRenderState.cpp
// FUNCTION: 0x00A23060
void ::Renderer::ThreadedGraphicsDriver::SetRenderState(int state, unsigned int value)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0xd;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    unsigned int packed = (unsigned int)(unsigned char)state | ((unsigned int)(unsigned char)value << 8);
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = packed;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A230E0_Renderer_ThreadedGraphicsDriver_SetSamplerState.cpp
// FUNCTION: 0x00A230E0
void ::Renderer::ThreadedGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    GraphicsCommandRing *r = commandRing;
    r->freeBytes = r->freeBytes - 12;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 12;
    }
    r = commandRing;
    *(int *)r->writeCursor = 14;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int *)r->writeCursor = (unsigned char)sampler | ((unsigned int)(unsigned char)state << 8);
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int *)r->writeCursor = value;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&commandRing->pendingCommands));
}

// From
// src/Rendering/0x00A23170_Renderer_ThreadedGraphicsDriver_CopyBackBufferToSurface.cpp
// FUNCTION: 0x00A23170
void ::Renderer::ThreadedGraphicsDriver::CopyBackBufferToSurface(void *target, int backBufferIndex)
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes - 12;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 12;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0x10;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = target;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = backBufferIndex;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((volatile LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23200_Renderer_ThreadedGraphicsDriver_UnbindRenderTarget.cpp
// FUNCTION: 0x00A23200
void ::Renderer::ThreadedGraphicsDriver::UnbindRenderTarget(unsigned int index)
{
    GraphicsCommandRing *r = commandRing;
    r->freeBytes += -8;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes += -8;
    }
    r = commandRing;
    *(int *)r->writeCursor = 5;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = index;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&commandRing->pendingCommands));
}

// From src/Rendering/0x00A23270_Renderer_ThreadedGraphicsDriver_StretchRect.cpp
// FUNCTION: 0x00A23270
void ::Renderer::ThreadedGraphicsDriver::StretchRect(void *src, void *dst, const tagRECT *srcRect,
                                                     const tagRECT *dstRect, int filter)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 0x18;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x18;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x21;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = src;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = dst;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = (void *)srcRect;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = (void *)dstRect;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = filter;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23330_Renderer_ThreadedGraphicsDriver_BindSwapSurface.cpp
// FUNCTION: 0x00A23330
void ::Renderer::ThreadedGraphicsDriver::BindSwapSurface(Graphics::SwapChain *surface)
{
    char *ring = (char *)commandRing;
    *(int *)(ring + 0x60000c) -= 8;
    if (*(int *)(ring + 0x60000c) <= 0)
    {
        g_graphics->WaitForRenderThread();
        *(int *)(ring + 0x60000c) -= 8;
    }
    ring = (char *)commandRing;
    **(int **)(ring + 0x600000) = 6;
    *(char **)(ring + 0x600000) += 4;
    ring = (char *)commandRing;
    *(void **)*(char **)(ring + 0x600000) = surface;
    *(char **)(ring + 0x600000) += 4;
    ring = (char *)commandRing;
    InterlockedIncrement((long *)(ring + 0x600010));
}

// From
// src/Rendering/0x00A233A0_Renderer_ThreadedGraphicsDriver_PresentSurface.cpp
// FUNCTION: 0x00A233A0
void ::Renderer::ThreadedGraphicsDriver::PresentSurface(Graphics::SwapChain *surface)
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 7;
    ring->writeCursor = (char *)ring->writeCursor + sizeof(void *);
    ring = commandRing;
    *(void **)ring->writeCursor = surface;
    ring->writeCursor = (char *)ring->writeCursor + sizeof(void *);
    InterlockedIncrement((long volatile *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23410_Renderer_ThreadedGraphicsDriver_PresentSurfaceRect.cpp
// FUNCTION: 0x00A23410
void ::Renderer::ThreadedGraphicsDriver::PresentSurfaceRect(Graphics::SwapChain *surface, int a, int b, int c, int d,
                                                            HWND__ *e)
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes = ring->freeBytes - 0x1c;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 0x1c;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 8;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    ring = commandRing;
    *(void **)ring->writeCursor = surface;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    ring = commandRing;
    *(int *)ring->writeCursor = a;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    ring = commandRing;
    *(int *)ring->writeCursor = b;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    ring = commandRing;
    *(int *)ring->writeCursor = c;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    ring = commandRing;
    *(int *)ring->writeCursor = d;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    ring = commandRing;
    *(HWND__ **)ring->writeCursor = e;
    ring->writeCursor = (char *)ring->writeCursor + 4;

    InterlockedIncrement((long *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A234F0_Renderer_ThreadedGraphicsDriver_SetRenderTargetTexture.cpp
// FUNCTION: 0x00A234F0
void ::Renderer::ThreadedGraphicsDriver::SetRenderTargetTexture(Graphics::RenderTarget *texture, int index, bool a,
                                                                bool b)
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 20;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 20;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 9;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = texture;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = index;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = a ? 1 : 0;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = b ? 1 : 0;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
    *((unsigned int *)texture + 5) |= 0x100;
}

// From src/Rendering/0x00A235C0_Renderer_ThreadedGraphicsDriver_vfunction68.cpp
// FUNCTION: 0x00A235C0
void ::Renderer::ThreadedGraphicsDriver::ApplyViewport(void *object)
{
    GraphicsCommandRing *r = commandRing;
    r->freeBytes += -8;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes += -8;
    }
    r = commandRing;
    *(int *)r->writeCursor = 10;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(void **)r->writeCursor = object;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((long *)&commandRing->pendingCommands);
}

// From src/Rendering/0x00A23630_Renderer_ThreadedGraphicsDriver_SetTexture.cpp
// FUNCTION: 0x00A23630
void ::Renderer::ThreadedGraphicsDriver::SetTexture(void *texture, int stage)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 12;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 12;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0xf;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = texture;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = stage;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A236C0_Renderer_ThreadedGraphicsDriver_SetShaderParameterData.cpp
// FUNCTION: 0x00A236C0
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterData(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, const void *data, int size)
{
    GraphicsCommandRing *ring = commandRing;
    int total = size + 0x10;
    ring->freeBytes -= total;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= total;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0x16;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = shader;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(D3DDriver::ShaderParameter **)ring->writeCursor = parameter;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = size;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    memcpy(ring->writeCursor, data, size);
    ring->writeCursor = (char *)ring->writeCursor + size;
    InterlockedIncrement(reinterpret_cast<volatile LONG *>(&commandRing->pendingCommands));
}

// From
// src/Rendering/0x00A23780_Renderer_ThreadedGraphicsDriver_SetShaderConstants.cpp
// FUNCTION: 0x00A23780
void ::Renderer::ThreadedGraphicsDriver::SetShaderConstants(int startRegister, const void *data, int count, bool vertex,
                                                            bool isFloat)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 0x18;
    int left = ring->freeBytes;
    if (left > 0)
        goto skip;
    g_graphics->WaitForRenderThread();
    ring->freeBytes -= 0x18;
skip:;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x17;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = startRegister;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(const void **)ring->writeCursor = data;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = count;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = (unsigned int)(vertex != false);
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = (unsigned int)(isFloat != false);
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23850_Renderer_ThreadedGraphicsDriver_SetShaderParameterScalar.cpp
// FUNCTION: 0x00A23850
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterScalar(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, const float *data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(shader, parameter, data, 4);
}

// From
// src/Rendering/0x00A23870_Renderer_ThreadedGraphicsDriver_SetShaderParameterFloat4.cpp
// FUNCTION: 0x00A23870
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterFloat4(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, float *data)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes += -0x1c;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes += -0x1c;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0x18;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = shader;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(D3DDriver::ShaderParameter **)ring->writeCursor = parameter;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = data[0];
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = data[1];
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = data[2];
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(float *)ring->writeCursor = data[3];
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23960_Renderer_ThreadedGraphicsDriver_SetShaderParameterVector.cpp
// FUNCTION: 0x00A23960
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterVector(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, const float *data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(shader, parameter, data, 0x10);
}

// From
// src/Rendering/0x00A23980_Renderer_ThreadedGraphicsDriver_SetShaderParameterMatrix.cpp
// FUNCTION: 0x00A23980
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterMatrix(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, const float *data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(shader, parameter, data, 0x40);
}

// From
// src/Rendering/0x00A239A0_Renderer_ThreadedGraphicsDriver_SetShaderParameterBool.cpp
// FUNCTION: 0x00A239A0
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterBool(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, bool value)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 16;
    int left = ring->freeBytes;
    if (!(left > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 16;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x22;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(void **)ring->writeCursor = shader;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(D3DDriver::ShaderParameter **)ring->writeCursor = parameter;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = (unsigned int)(value != false);
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23A40_Renderer_ThreadedGraphicsDriver_SetShaderParameterData_Thunk.cpp
// FUNCTION: 0x00A23A40
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterData(Graphics::Shader *shader, D3DDriver::ShaderParameter *parameter, void *data, int size)
{
    SetShaderParameterData(shader, parameter, (const void *)data, size);
}

// From
// src/Rendering/0x00A23A50_Renderer_ThreadedGraphicsDriver_SetVertexShaderConstantsFloat.cpp
// FUNCTION: 0x00A23A50
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void *data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void *)data, count, true, true);
}

// From
// src/Rendering/0x00A23A70_Renderer_ThreadedGraphicsDriver_SetVertexShaderConstantsInt.cpp
// FUNCTION: 0x00A23A70
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, void *data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void *)data, count, true, false);
}

// From
// src/Rendering/0x00A23A90_Renderer_ThreadedGraphicsDriver_SetPixelShaderConstantsFloat.cpp
// FUNCTION: 0x00A23A90
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, void *data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void *)data, count, false, true);
}

// From
// src/Rendering/0x00A23AB0_Renderer_ThreadedGraphicsDriver_SetPixelShaderConstantsInt.cpp
// FUNCTION: 0x00A23AB0
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, void *data, int count)
{
    ThreadedGraphicsDriver::SetShaderConstants(startRegister, (const void *)data, count, false, false);
}

// From
// src/Rendering/0x00A23AD0_Renderer_ThreadedGraphicsDriver_SetShaderConstants_Thunk.cpp
// FUNCTION: 0x00A23AD0
void ::Renderer::ThreadedGraphicsDriver::SetShaderConstants(int startRegister, void *data, int count, bool vertex,
                                                            bool isFloat)
{
    SetShaderConstants(startRegister, (const void *)data, count, vertex, isFloat);
}

// From
// src/Rendering/0x00A23AE0_Renderer_ThreadedGraphicsDriver_UploadTextureLevel.cpp
// FUNCTION: 0x00A23AE0
void ::Renderer::ThreadedGraphicsDriver::UploadTextureLevel(Graphics::Texture2D *texture, int level, int *rect,
                                                            Graphics::LockedRect *source, unsigned int flags)
{
    texture->UnlockMutex();
    GraphicsCommandRing *ring = commandRing;
    int extra = texture->lockedSpan;
    ring->freeBytes -= 0x24;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x24;
    }
    GraphicsCommandRing *r = commandRing;
    *(int *)r->writeCursor = 0x25;
    void **ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(void **)r->writeCursor = texture;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(int *)r->writeCursor = level;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect[0];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect[2];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect[3];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect[1];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(unsigned int *)r->writeCursor = flags;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    r = commandRing;
    *(int *)r->writeCursor = extra;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char *)*ppvVar1 + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

#pragma intrinsic(memcpy)

// FUNCTION: 0x00A23BF0
void ::Renderer::ThreadedGraphicsDriver::SetGammaRamp(const unsigned short *red, const unsigned short *green,
                                                      const unsigned short *blue)
{
    ::Renderer::GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 8;
    if (!(ring->freeBytes > 0))
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int *)ring->writeCursor = 0x24;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    char *buf = (char *)::operator new(0x600);
    memcpy(buf, red, 512);
    memcpy(buf + 0x200, red, 512);
    memcpy(buf + 0x400, red, 512);
    ring = commandRing;
    *(char **)ring->writeCursor = buf;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

#pragma function(memcpy)

// From src/Rendering/0x00A23CC0_Renderer_ThreadedGraphicsDriver_SaveToFile.cpp
// FUNCTION: 0x00A23CC0
void ::Renderer::ThreadedGraphicsDriver::SaveToFile(Graphics::SwapChain *swapChain, const ECBase::ECString &path,
                                                    int format, int mode, Graphics::Rect rect,
                                                    ECFileAccess::ImageTextInfo *info, bool asynchronous)
{
    int delta = -0x428;
    GraphicsCommandRing *r = commandRing;
    r->freeBytes += delta;
    if (r->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        r->freeBytes += delta;
    }
    r = commandRing;
    *(int *)r->writeCursor = 0x27;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *static_cast<Graphics::SwapChain **>(r->writeCursor) = swapChain;
    r->writeCursor = (char *)r->writeCursor + 4;

    const void *src = path.c_str();
    r = commandRing;
    memcpy(r->writeCursor, src, 0x400);
    r->writeCursor = (char *)r->writeCursor + 0x400;

    r = commandRing;
    *(int *)r->writeCursor = format;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = mode;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect.x;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect.y;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect.width;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(int *)r->writeCursor = rect.height;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *static_cast<ECFileAccess::ImageTextInfo **>(r->writeCursor) = info;
    r->writeCursor = (char *)r->writeCursor + 4;
    r = commandRing;
    *(unsigned *)r->writeCursor = (asynchronous != false) ? 1u : 0u;
    r->writeCursor = (char *)r->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23E20_Renderer_ThreadedGraphicsDriver_SaveToFileOther.cpp
// FUNCTION: 0x00A23E20
void ::Renderer::ThreadedGraphicsDriver::SaveToFileOther(Graphics::RenderTarget *target, const ECBase::ECString &path,
                                                         int format, Graphics::Rect rect,
                                                         ECFileAccess::ImageTextInfo *info)
{
    GraphicsCommandRing *ring = commandRing;
    ring->freeBytes -= 0x420;
    if (ring->freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x420;
    }
    ring = commandRing;
    *(int *)ring->writeCursor = 0x28;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *static_cast<Graphics::RenderTarget **>(ring->writeCursor) = target;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    const void *src = path.c_str();
    ring = commandRing;
    memcpy(ring->writeCursor, src, 0x400);
    ring->writeCursor = (char *)ring->writeCursor + 0x400;
    ring = commandRing;
    *(int *)ring->writeCursor = format;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect.x;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect.y;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect.width;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *(int *)ring->writeCursor = rect.height;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    ring = commandRing;
    *static_cast<ECFileAccess::ImageTextInfo **>(ring->writeCursor) = info;
    ring->writeCursor = (char *)ring->writeCursor + 4;
    InterlockedIncrement((LONG *)&commandRing->pendingCommands);
}
