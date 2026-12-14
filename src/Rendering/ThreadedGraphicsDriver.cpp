// The original translation unit of the object 0x00A21F10..0x00A23F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/ThreadedGraphicsDriver.h"
#include "Graphics/LockFlags.h"
#include "Graphics/RenderStream.h"
#include "ECBase/ECString.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture2D.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/Batch.h"
#include "Graphics/GraphicsDriver.h"
#include "CSCommandHandler.h"
#include <string.h>
#include "Resources.h"
#pragma function(memcpy)

Eclipse::IGraphicsInternal *g_graphics;

inline void Renderer::GraphicsCommandRing::Reserve(int bytes)
{
    freeBytes -= bytes;
    if (freeBytes <= 0)
    {
        g_graphics->WaitForRenderThread();
        freeBytes -= bytes;
    }
}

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
Graphics::VertexRenderStream * ::Renderer::ThreadedGraphicsDriver::CreateVertexStream(const void *a1, unsigned int a2,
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
    Graphics::RenderStream *a1, ECBase::ECDynArray< ::Renderer::VertexStreamEntry> *a2, unsigned int a3,
    unsigned int a4, int a5, int a6, int a7, GraphicsStructures::VertexElement *a8, int a9, int a10, bool a11)
{
    return wrappedDriver->CreateIndexedBatch(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

// From src/Rendering/0x00A21F70_Renderer_ThreadedGraphicsDriver_CreateBatch.cpp
// FUNCTION: 0x00A21F70
Graphics::Batch * ::Renderer::ThreadedGraphicsDriver::CreateBatch(
    ECBase::ECDynArray< ::Renderer::VertexStreamEntry> *a1, unsigned int a2, unsigned int a3, unsigned int a4,
    GraphicsStructures::VertexElement *a5, int a6)
{
    return wrappedDriver->CreateBatch(a1, a2, a3, a4, a5, a6);
}

// From
// src/Rendering/0x00A21F80_Renderer_ThreadedGraphicsDriver_CreateBatchWithPrimitive.cpp
// FUNCTION: 0x00A21F80
Graphics::Batch * ::Renderer::ThreadedGraphicsDriver::CreateBatchWithPrimitive(
    ECBase::ECDynArray< ::Renderer::VertexStreamEntry> *a1, int a2, int a3, int a4, int a5,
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
void ::Renderer::ThreadedGraphicsDriver::DrawBatchRange(Graphics::Batch *a0, int a1, int a2, int a3, int a4,
                                                        const D3DDriver::VertexStreamBinding *a5,
                                                        Graphics::IndexRenderStream *a6)
{
}

// From
// src/Rendering/0x00A220D0_Renderer_ThreadedGraphicsDriver_DrawBatchIndexedRange.cpp
// FUNCTION: 0x00A220D0
void ::Renderer::ThreadedGraphicsDriver::DrawBatchIndexedRange(Graphics::Batch *a0, int a1, int a2, int a3, int a4,
                                                               int a5, int a6, int a7,
                                                               const D3DDriver::VertexStreamBinding *a8,
                                                               Graphics::IndexRenderStream *a9)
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
Graphics::RenderTarget * ::Renderer::ThreadedGraphicsDriver::CreateTextureRenderTarget(Graphics::TextureInternal *a1,
                                                                                       int a2, int a3)
{
    return wrappedDriver->CreateTextureRenderTarget(a1, a2, a3);
}

// From src/Rendering/0x00A22140_Renderer_ThreadedGraphicsDriver_vfunction72.cpp
// FUNCTION: 0x00A22140
void ::Renderer::ThreadedGraphicsDriver::vfunction72(Graphics::TextureInternal *texture, int sampler)
{
    SetTexture(texture, sampler);
}

// From src/Rendering/0x00A22150_Renderer_ThreadedGraphicsDriver_vfunction69.cpp
// FUNCTION: 0x00A22150
int ::Renderer::ThreadedGraphicsDriver::vfunction69(
    Graphics::PixelShader *shader,
    const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    return wrappedDriver->vfunction69(shader, name);
}

// From src/Rendering/0x00A22160_Renderer_ThreadedGraphicsDriver_vfunction70.cpp
// FUNCTION: 0x00A22160
D3DDriver::ShaderParameter * ::Renderer::ThreadedGraphicsDriver::vfunction70(
    Graphics::Shader *shader,
    const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    return wrappedDriver->vfunction70(shader, name);
}

// FUNCTION: 0x00A22170
void ::Renderer::ThreadedGraphicsDriver::LockTexture(Graphics::Texture2D *texture, int level, const tagRECT *rect,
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
        ring->writeCursor = ring->commandBuffer;
        ring->readCursor = ring->commandBuffer;
        ring->bufferEnd = ring->commandBuffer + sizeof(ring->commandBuffer) / sizeof(unsigned int);
        ring->freeBytes = sizeof(ring->commandBuffer);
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
::Renderer::IUmbraRenderer * ::Renderer::ThreadedGraphicsDriver::GetUmbraRenderer()
{
    return wrappedDriver->GetUmbraRenderer();
}

// From
// src/Rendering/0x00A222C0_Renderer_ThreadedGraphicsDriver_DestroyUmbraRenderer.cpp
// FUNCTION: 0x00A222C0
void ::Renderer::ThreadedGraphicsDriver::DestroyUmbraRenderer(::Renderer::IUmbraRenderer *renderer)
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
        delete commandRing;
    }
    commandRing = 0;
}

// From src/Rendering/0x00A22300_Renderer_ThreadedGraphicsDriver_GetDevice.cpp
// FUNCTION: 0x00A22300
IDirect3DDevice9 * ::Renderer::ThreadedGraphicsDriver::GetDevice()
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
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroySwapChain);
    commandRing->PushPtr(swapChain);
    InterlockedIncrement(&commandRing->pendingCommands);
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
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyViewport);
    commandRing->PushPtr(viewport);
    InterlockedIncrement(&commandRing->pendingCommands);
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
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyStream);
    commandRing->PushPtr(stream);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A224C0_Renderer_ThreadedGraphicsDriver_DestroyBatch.cpp
// FUNCTION: 0x00A224C0
void ::Renderer::ThreadedGraphicsDriver::DestroyBatch(Graphics::Batch *batch)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyBatch(batch);
        return;
    }
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyBatch);
    commandRing->PushPtr(batch);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22550_Renderer_ThreadedGraphicsDriver_DestroyShader.cpp
// FUNCTION: 0x00A22550
void ::Renderer::ThreadedGraphicsDriver::DestroyShader(Graphics::Shader *shader)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyShader(shader);
        return;
    }
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyShader);
    commandRing->PushPtr(shader);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A225E0_Renderer_ThreadedGraphicsDriver_DestroyTexture.cpp
// FUNCTION: 0x00A225E0
void ::Renderer::ThreadedGraphicsDriver::DestroyTexture(Graphics::TextureInternal *texture)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyTexture(texture);
        return;
    }
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyTexture);
    commandRing->PushPtr(texture);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22670_Renderer_ThreadedGraphicsDriver_DestroyRenderTarget.cpp
// FUNCTION: 0x00A22670
void ::Renderer::ThreadedGraphicsDriver::DestroyRenderTarget(Graphics::RenderTarget *renderTarget)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyRenderTarget(renderTarget);
        return;
    }
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyRenderTarget);
    commandRing->PushPtr(renderTarget);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22700_Renderer_ThreadedGraphicsDriver_DestroyFontGlyphBatch.cpp
// FUNCTION: 0x00A22700
void ::Renderer::ThreadedGraphicsDriver::DestroyFontGlyphBatch(GraphicsStructures::FontGlyphBatch *batch)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->DestroyFontGlyphBatch(batch);
        return;
    }
    commandRing->Reserve(8);
    commandRing->PushInt(CmdDestroyFontGlyphBatch);
    commandRing->PushPtr(batch);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22790_Renderer_ThreadedGraphicsDriver_Clear.cpp
// FUNCTION: 0x00A22790
void ::Renderer::ThreadedGraphicsDriver::Clear(unsigned int flags)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdClear);
    commandRing->PushInt(flags);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22800_Renderer_ThreadedGraphicsDriver_BeginScene.cpp
// FUNCTION: 0x00A22800
void ::Renderer::ThreadedGraphicsDriver::BeginScene()
{
    commandRing->Reserve(4);
    commandRing->PushInt(CmdBeginScene);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22860_Renderer_ThreadedGraphicsDriver_EndScene.cpp
// FUNCTION: 0x00A22860
void ::Renderer::ThreadedGraphicsDriver::EndScene()
{
    commandRing->Reserve(4);
    commandRing->PushInt(CmdEndScene);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A228C0_Renderer_ThreadedGraphicsDriver_Present.cpp
// FUNCTION: 0x00A228C0
bool ::Renderer::ThreadedGraphicsDriver::Present()
{
    commandRing->Reserve(4);
    commandRing->PushInt(CmdPresent);
    InterlockedIncrement(&commandRing->pendingCommands);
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
    commandRing->Reserve(0x14);
    commandRing->PushInt(CmdSetClearColor);
    commandRing->PushFloat(r);
    commandRing->PushFloat(g);
    commandRing->PushFloat(b);
    commandRing->PushFloat(a);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22A20_Renderer_ThreadedGraphicsDriver_SetClearDepth.cpp
// FUNCTION: 0x00A22A20
void ::Renderer::ThreadedGraphicsDriver::SetClearDepth(float z)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId)
    {
        wrappedDriver->SetClearDepth(z);
        return;
    }
    commandRing->Reserve(8);
    commandRing->PushInt(CmdSetClearDepth);
    commandRing->PushFloat(z);
    InterlockedIncrement(&commandRing->pendingCommands);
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
    commandRing->Reserve(8);
    commandRing->PushInt(CmdSetClearStencil);
    commandRing->PushInt(stencil);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22B40_Renderer_ThreadedGraphicsDriver_SetScissorRect.cpp
// FUNCTION: 0x00A22B40
void ::Renderer::ThreadedGraphicsDriver::SetScissorRect(const tagRECT *rect)
{
    commandRing->Reserve(0x14);
    commandRing->PushInt(CmdSetScissorRect);
    commandRing->PushInt(rect->left);
    commandRing->PushInt(rect->top);
    commandRing->PushInt(rect->right);
    commandRing->PushInt(rect->bottom);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A22BF0_Renderer_ThreadedGraphicsDriver_DrawBatch.cpp
// FUNCTION: 0x00A22BF0
void ::Renderer::ThreadedGraphicsDriver::DrawBatch(Graphics::Batch *batch, int instances, int offset,
                                                   const D3DDriver::VertexStreamBinding *streamBinding,
                                                   Graphics::IndexRenderStream *indexStream)
{
    if (batch->GetFlags() & 0x10)
    {
        if (batch->indexed)
        {
            commandRing->Reserve(0x2c);
            commandRing->PushInt(CmdDrawBatchIndexedRange);
            commandRing->PushPtr(batch);
            commandRing->PushPtr(streamBinding);
            commandRing->PushPtr(indexStream);
            commandRing->PushInt(batch->GetParam());
            commandRing->PushInt(batch->GetResourceContext());
            commandRing->PushInt(batch->GetVertexCount());
            commandRing->PushInt(batch->GetStartIndex());
            commandRing->PushInt(batch->GetPrimitiveCount());
            commandRing->PushInt(instances);
            commandRing->PushInt(offset);
            InterlockedIncrement(&commandRing->pendingCommands);
            return;
        }
        commandRing->Reserve(0x20);
        commandRing->PushInt(CmdDrawBatchRange);
        commandRing->PushPtr(batch);
        commandRing->PushPtr(streamBinding);
        commandRing->PushPtr(indexStream);
        commandRing->PushInt(batch->GetParam());
        commandRing->PushInt(batch->GetPrimitiveCount());
        commandRing->PushInt(instances);
        commandRing->PushInt(offset);
        InterlockedIncrement(&commandRing->pendingCommands);
        return;
    }
    commandRing->Reserve(0x18);
    commandRing->PushInt(CmdDrawBatch);
    commandRing->PushPtr(batch);
    commandRing->PushPtr(streamBinding);
    commandRing->PushPtr(indexStream);
    commandRing->PushInt(instances);
    commandRing->PushInt(offset);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// FUNCTION: 0x00A22E60
void *Renderer::ThreadedGraphicsDriver::LockBuffer(Graphics::RenderStream *stream, unsigned int offset,
                                                   unsigned int size, unsigned int flags)
{
    stream->lockState.offset = offset;
    stream->lockState.flags = flags;
    // The read-only and writable paths both return the shadow buffer.
    char *r;
    switch (flags & Graphics::LockReadOnly)
    {
    case 0:
        stream->lockState.size = size;
        r = stream->GetShadowCopy();
        break;
    default:
        stream->lockState.size = size;
        r = stream->GetShadowCopy();
        break;
    }
    return r + offset;
}

// FUNCTION: 0x00A22EA0
void ::Renderer::ThreadedGraphicsDriver::UnlockBuffer(Graphics::RenderStream *stream)
{
    if ((stream->lockState.flags & Graphics::LockReadOnly) != 0)
    {
        stream->lockState.flags = 0;
        stream->lockState.offset = 0;
        stream->lockState.size = 0;
        return;
    }
    unsigned int size = stream->lockState.size;
    if (size == 0)
    {
        size = stream->GetSizeInBytes();
    }
    commandRing->Reserve(0x14);
    commandRing->PushInt(CmdUnlockBuffer);
    commandRing->PushPtr(stream);
    commandRing->PushInt(stream->lockState.offset);
    commandRing->PushInt(size);
    commandRing->PushInt(stream->lockState.flags);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// FUNCTION: 0x00A22F80
void ::Renderer::ThreadedGraphicsDriver::SetPixelShader(Graphics::Shader *shader)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdSetPixelShader);
    commandRing->PushPtr(shader);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A22FF0_Renderer_ThreadedGraphicsDriver_SetVertexShader.cpp
// FUNCTION: 0x00A22FF0
void ::Renderer::ThreadedGraphicsDriver::SetVertexShader(Graphics::Shader *shader)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdSetVertexShader);
    commandRing->PushPtr(shader);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23060_Renderer_ThreadedGraphicsDriver_SetRenderState.cpp
// FUNCTION: 0x00A23060
void ::Renderer::ThreadedGraphicsDriver::SetRenderState(int state, unsigned int value)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdSetRenderState);
    unsigned int packed = static_cast<unsigned char>(state) | (static_cast<unsigned char>(value) << 8);
    commandRing->PushInt(packed);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A230E0_Renderer_ThreadedGraphicsDriver_SetSamplerState.cpp
// FUNCTION: 0x00A230E0
void ::Renderer::ThreadedGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    commandRing->Reserve(12);
    commandRing->PushInt(CmdSetSamplerState);
    commandRing->PushInt(static_cast<unsigned char>(sampler) | (static_cast<unsigned char>(state) << 8));
    commandRing->PushInt(value);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23170_Renderer_ThreadedGraphicsDriver_CopyBackBufferToSurface.cpp
// FUNCTION: 0x00A23170
void ::Renderer::ThreadedGraphicsDriver::CopyBackBufferToSurface(Graphics::RenderTarget *target, int backBufferIndex)
{
    commandRing->Reserve(12);
    commandRing->PushInt(CmdCopyBackBufferToSurface);
    commandRing->PushPtr(target);
    commandRing->PushInt(backBufferIndex);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23200_Renderer_ThreadedGraphicsDriver_UnbindRenderTarget.cpp
// FUNCTION: 0x00A23200
void ::Renderer::ThreadedGraphicsDriver::UnbindRenderTarget(unsigned int index)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdUnbindRenderTarget);
    commandRing->PushInt(index);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A23270_Renderer_ThreadedGraphicsDriver_StretchRect.cpp
// FUNCTION: 0x00A23270
void ::Renderer::ThreadedGraphicsDriver::StretchRect(Graphics::RenderTarget *src, Graphics::RenderTarget *dst,
                                                     const tagRECT *srcRect, const tagRECT *dstRect, int filter)
{
    commandRing->Reserve(0x18);
    commandRing->PushInt(CmdStretchRect);
    commandRing->PushPtr(src);
    commandRing->PushPtr(dst);
    commandRing->PushPtr(srcRect);
    commandRing->PushPtr(dstRect);
    commandRing->PushInt(filter);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23330_Renderer_ThreadedGraphicsDriver_BindSwapSurface.cpp
// FUNCTION: 0x00A23330
void ::Renderer::ThreadedGraphicsDriver::BindSwapSurface(Graphics::SwapChain *surface)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdBindSwapSurface);
    commandRing->PushPtr(surface);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A233A0_Renderer_ThreadedGraphicsDriver_PresentSurface.cpp
// FUNCTION: 0x00A233A0
void ::Renderer::ThreadedGraphicsDriver::PresentSurface(Graphics::SwapChain *surface)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdPresentSurface);
    commandRing->PushPtr(surface);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23410_Renderer_ThreadedGraphicsDriver_PresentSurfaceRect.cpp
// FUNCTION: 0x00A23410
void ::Renderer::ThreadedGraphicsDriver::PresentSurfaceRect(Graphics::SwapChain *surface, int a, int b, int c, int d,
                                                            HWND__ *e)
{
    commandRing->Reserve(0x1c);
    commandRing->PushInt(CmdPresentSurfaceRect);

    commandRing->PushPtr(surface);

    commandRing->PushInt(a);

    commandRing->PushInt(b);

    commandRing->PushInt(c);

    commandRing->PushInt(d);

    commandRing->PushPtr(e);

    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A234F0_Renderer_ThreadedGraphicsDriver_SetRenderTargetTexture.cpp
// FUNCTION: 0x00A234F0
void ::Renderer::ThreadedGraphicsDriver::SetRenderTargetTexture(Graphics::RenderTarget *texture, int index, bool a,
                                                                bool b)
{
    commandRing->Reserve(20);
    commandRing->PushInt(CmdSetRenderTargetTexture);
    commandRing->PushPtr(texture);
    commandRing->PushInt(index);
    commandRing->PushInt(a ? 1 : 0);
    commandRing->PushInt(b ? 1 : 0);
    InterlockedIncrement(&commandRing->pendingCommands);
    texture->flags |= 0x100;
}

// From src/Rendering/0x00A235C0_Renderer_ThreadedGraphicsDriver_vfunction68.cpp
// FUNCTION: 0x00A235C0
void ::Renderer::ThreadedGraphicsDriver::ApplyViewport(Graphics::IViewport *viewport)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdApplyViewport);
    commandRing->PushPtr(viewport);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From src/Rendering/0x00A23630_Renderer_ThreadedGraphicsDriver_SetTexture.cpp
// FUNCTION: 0x00A23630
void ::Renderer::ThreadedGraphicsDriver::SetTexture(Graphics::TextureInternal *texture, int stage)
{
    commandRing->Reserve(12);
    commandRing->PushInt(CmdSetTexture);
    commandRing->PushPtr(texture);
    commandRing->PushInt(stage);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A236C0_Renderer_ThreadedGraphicsDriver_SetShaderParameterData.cpp
// FUNCTION: 0x00A236C0
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterData(Graphics::Shader *shader,
                                                                D3DDriver::ShaderParameter *parameter, const void *data,
                                                                int size)
{
    commandRing->Reserve(size + 0x10);
    commandRing->PushInt(CmdSetShaderParameterData);
    commandRing->PushPtr(shader);
    commandRing->PushPtr(parameter);
    commandRing->PushInt(size);
    commandRing->PushBytes(data, size);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23780_Renderer_ThreadedGraphicsDriver_SetShaderConstants.cpp
// FUNCTION: 0x00A23780
void ::Renderer::ThreadedGraphicsDriver::SetShaderConstants(int startRegister, const void *data, int count, bool vertex,
                                                            bool isFloat)
{
    commandRing->Reserve(0x18);
    commandRing->PushInt(CmdSetShaderConstants);
    commandRing->PushInt(startRegister);
    commandRing->PushPtr(data);
    commandRing->PushInt(count);
    commandRing->PushInt(vertex ? 1 : 0);
    commandRing->PushInt(isFloat ? 1 : 0);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23850_Renderer_ThreadedGraphicsDriver_SetShaderParameterScalar.cpp
// FUNCTION: 0x00A23850
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterScalar(Graphics::Shader *shader,
                                                                  D3DDriver::ShaderParameter *parameter,
                                                                  const float *data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(shader, parameter, data, 4);
}

// From
// src/Rendering/0x00A23870_Renderer_ThreadedGraphicsDriver_SetShaderParameterFloat4.cpp
// FUNCTION: 0x00A23870
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterFloat4(Graphics::Shader *shader,
                                                                  D3DDriver::ShaderParameter *parameter, float *data)
{
    commandRing->Reserve(0x1c);
    commandRing->PushInt(CmdSetShaderParameterFloat4);
    commandRing->PushPtr(shader);
    commandRing->PushPtr(parameter);
    commandRing->PushFloat(data[0]);
    commandRing->PushFloat(data[1]);
    commandRing->PushFloat(data[2]);
    commandRing->PushFloat(data[3]);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23960_Renderer_ThreadedGraphicsDriver_SetShaderParameterVector.cpp
// FUNCTION: 0x00A23960
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterVector(Graphics::Shader *shader,
                                                                  D3DDriver::ShaderParameter *parameter,
                                                                  const float *data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(shader, parameter, data, 0x10);
}

// From
// src/Rendering/0x00A23980_Renderer_ThreadedGraphicsDriver_SetShaderParameterMatrix.cpp
// FUNCTION: 0x00A23980
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterMatrix(Graphics::Shader *shader,
                                                                  D3DDriver::ShaderParameter *parameter,
                                                                  const float *data)
{
    ThreadedGraphicsDriver::SetShaderParameterData(shader, parameter, data, 0x40);
}

// From
// src/Rendering/0x00A239A0_Renderer_ThreadedGraphicsDriver_SetShaderParameterBool.cpp
// FUNCTION: 0x00A239A0
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterBool(Graphics::Shader *shader,
                                                                D3DDriver::ShaderParameter *parameter, bool value)
{
    commandRing->Reserve(16);
    commandRing->PushInt(CmdSetShaderParameterBool);
    commandRing->PushPtr(shader);
    commandRing->PushPtr(parameter);
    commandRing->PushInt(value ? 1 : 0);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23A40_Renderer_ThreadedGraphicsDriver_SetShaderParameterData_Thunk.cpp
// FUNCTION: 0x00A23A40
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterData(Graphics::Shader *shader,
                                                                D3DDriver::ShaderParameter *parameter, const void *data,
                                                                unsigned int size)
{
    const int commandSize = size;
    SetShaderParameterData(shader, parameter, data, commandSize);
}

// From
// src/Rendering/0x00A23A50_Renderer_ThreadedGraphicsDriver_SetVertexShaderConstantsFloat.cpp
// FUNCTION: 0x00A23A50
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, const float *data, int count)
{
    SetShaderConstants(startRegister, data, count, true, true);
}

// From
// src/Rendering/0x00A23A70_Renderer_ThreadedGraphicsDriver_SetVertexShaderConstantsInt.cpp
// FUNCTION: 0x00A23A70
void ::Renderer::ThreadedGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, int *data, int count)
{
    SetShaderConstants(startRegister, static_cast<const void *>(data), count, true, false);
}

// From
// src/Rendering/0x00A23A90_Renderer_ThreadedGraphicsDriver_SetPixelShaderConstantsFloat.cpp
// FUNCTION: 0x00A23A90
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, const float *data, int count)
{
    SetShaderConstants(startRegister, data, count, false, true);
}

// From
// src/Rendering/0x00A23AB0_Renderer_ThreadedGraphicsDriver_SetPixelShaderConstantsInt.cpp
// FUNCTION: 0x00A23AB0
void ::Renderer::ThreadedGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, int *data, int count)
{
    SetShaderConstants(startRegister, static_cast<const void *>(data), count, false, false);
}

// From
// src/Rendering/0x00A23AD0_Renderer_ThreadedGraphicsDriver_SetShaderConstants_Thunk.cpp
// FUNCTION: 0x00A23AD0
void ::Renderer::ThreadedGraphicsDriver::SetShaderConstants(int startRegister, void *data, int count, bool vertex,
                                                            bool isFloat)
{
    SetShaderConstants(startRegister, static_cast<const void *>(data), count, vertex, isFloat);
}

// From
// src/Rendering/0x00A23AE0_Renderer_ThreadedGraphicsDriver_UploadTextureLevel.cpp
// FUNCTION: 0x00A23AE0
void ::Renderer::ThreadedGraphicsDriver::UploadTextureLevel(Graphics::Texture2D *texture, int level,
                                                            const tagRECT *rect, Graphics::LockedRect *source,
                                                            unsigned int flags)
{
    texture->UnlockMutex();
    const int lockedSpan = texture->lockedSpan;
    commandRing->Reserve(0x24);
    commandRing->PushInt(CmdUploadTextureLevel);
    commandRing->PushPtr(texture);
    commandRing->PushInt(level);
    commandRing->PushInt(rect->left);
    commandRing->PushInt(rect->right);
    commandRing->PushInt(rect->bottom);
    commandRing->PushInt(rect->top);
    commandRing->PushInt(flags);
    commandRing->PushInt(lockedSpan);
    InterlockedIncrement(&commandRing->pendingCommands);
}

#pragma intrinsic(memcpy)

// FUNCTION: 0x00A23BF0
void ::Renderer::ThreadedGraphicsDriver::SetGammaRamp(const unsigned short *red, const unsigned short *green,
                                                      const unsigned short *blue)
{
    commandRing->Reserve(8);
    commandRing->PushInt(CmdSetGammaRamp);
    // The threaded path copies the red ramp into all three channels.
    unsigned short *buf = static_cast<unsigned short *>(::operator new(3 * 256 * sizeof(unsigned short)));
    memcpy(buf, red, 256 * sizeof(*buf));
    memcpy(buf + 256, red, 256 * sizeof(*buf));
    memcpy(buf + 512, red, 256 * sizeof(*buf));
    commandRing->PushPtr(buf);
    InterlockedIncrement(&commandRing->pendingCommands);
}

#pragma function(memcpy)

// From src/Rendering/0x00A23CC0_Renderer_ThreadedGraphicsDriver_SaveToFile.cpp
// FUNCTION: 0x00A23CC0
void ::Renderer::ThreadedGraphicsDriver::SaveToFile(Graphics::SwapChain *swapChain, const ECBase::ECString &path,
                                                    int format, int mode, Graphics::Rect rect,
                                                    ECFileAccess::ImageTextInfo *info, bool asynchronous)
{
    commandRing->Reserve(0x428);
    commandRing->PushInt(CmdSaveToFile);
    commandRing->PushPtr(swapChain);

    commandRing->PushBytes(path.c_str(), 0x400);

    commandRing->PushInt(format);
    commandRing->PushInt(mode);
    commandRing->PushInt(rect.x);
    commandRing->PushInt(rect.y);
    commandRing->PushInt(rect.width);
    commandRing->PushInt(rect.height);
    commandRing->PushPtr(info);
    commandRing->PushInt(asynchronous ? 1 : 0);
    InterlockedIncrement(&commandRing->pendingCommands);
}

// From
// src/Rendering/0x00A23E20_Renderer_ThreadedGraphicsDriver_SaveToFileOther.cpp
// FUNCTION: 0x00A23E20
void ::Renderer::ThreadedGraphicsDriver::SaveToFileOther(Graphics::RenderTarget *target, const ECBase::ECString &path,
                                                         int format, Graphics::Rect rect,
                                                         ECFileAccess::ImageTextInfo *info)
{
    commandRing->Reserve(0x420);
    commandRing->PushInt(CmdSaveToFileOther);
    commandRing->PushPtr(target);
    commandRing->PushBytes(path.c_str(), 0x400);
    commandRing->PushInt(format);
    commandRing->PushInt(rect.x);
    commandRing->PushInt(rect.y);
    commandRing->PushInt(rect.width);
    commandRing->PushInt(rect.height);
    commandRing->PushPtr(info);
    InterlockedIncrement(&commandRing->pendingCommands);
}
