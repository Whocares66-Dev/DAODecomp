// The original translation unit of the object 0x00A1ECB0..0x00A1FA00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/GraphicsCommandRing.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/D3DIndexStreamDriver.h"

template <class T> __forceinline T Read(Renderer::GraphicsCommandRing *r)
{
    T value = *(T *)r->readCursor;
    r->readCursor += sizeof(T) / 4;
    return value;
}

extern unsigned int g_renderThreadId;

// Command ids written by Renderer::ThreadedGraphicsDriver (one per recorded call).
enum GraphicsCommandId
{
    CmdBeginScene = 0,
    CmdEndScene = 1,
    CmdPresent = 2,
    CmdClear = 3,
    CmdSetScissorRect = 4,
    CmdUnbindRenderTarget = 5,
    CmdBindSwapSurface = 6,
    CmdPresentSurface = 7,
    CmdPresentSurfaceRect = 8,
    CmdSetRenderTargetTexture = 9,
    CmdApplyViewport = 10,
    CmdSetVertexShader = 11,
    CmdSetPixelShader = 12,
    CmdSetRenderState = 13,
    CmdSetSamplerState = 14,
    CmdSetTexture = 15,
    CmdCopyBackBufferToSurface = 16,
    CmdDrawBatch = 17,
    CmdDrawBatchRange = 18,
    CmdSetClearColor = 19,
    CmdSetClearDepth = 20,
    CmdSetClearStencil = 21,
    CmdSetShaderParameterData = 22,
    CmdSetShaderConstants = 23,
    CmdSetShaderParameterFloat4 = 24,
    CmdDestroySwapChain = 25,
    CmdDestroyViewport = 26,
    CmdDestroyStream = 27,
    CmdDestroyBatch = 28,
    CmdDestroyShader = 29,
    CmdDestroyTexture = 30,
    CmdDestroyRenderTarget = 31,
    CmdDestroyFontGlyphBatch = 32,
    CmdStretchRect = 33,
    CmdSetShaderParameterBool = 34,
    CmdDrawBatchIndexedRange = 35,
    CmdSetGammaRamp = 36,
    CmdUploadTextureLevel = 37,
    CmdUnlockBuffer = 38,
    CmdSaveToFile = 39,
    CmdSaveToFileOther = 40,
};

// From src/Rendering/0x00A1ECB0_Renderer_GraphicsCommandRing_SkipBytes.cpp
// FUNCTION: 0x00A1ECB0
void Renderer::GraphicsCommandRing::SkipBytes(unsigned int byteCount)
{
    unsigned int rem = byteCount & 3;
    int pad = 0;
    if (rem > 0)
    {
        pad = 4 - rem;
    }
    this->readCursor = (unsigned int *)((int)this->readCursor + pad + byteCount);
}

// FUNCTION: 0x00A1ECE0
void Renderer::RenderCommandProcessorTask::DrainAndReset()
{
    Renderer::GraphicsCommandRing *ring = this->threadedDriver->commandRing;
    while (ring->pendingCommands > 0)
    {
        Multithreading::ThreadManager *tm = Multithreading::ThreadManager::Get();
        if (tm->IsShuttingDown())
            return;
        Multithreading::Yield();
    }
    ring->readCursor = ring->commandBuffer;
    ring->writeCursor = ring;
    ring->freeBytes = 0x600000;
}

// FUNCTION: 0x00A1ED30
Renderer::RenderCommandProcessorTask::RenderCommandProcessorTask(Renderer::ThreadedGraphicsDriver *threadedDriver)
    : Multithreading::Task(2)
{
    this->wrappedDriver = threadedDriver->GetWrappedDriver();
    this->threadedDriver = threadedDriver;
}

// FUNCTION: 0x00A1EDA0
void Renderer::RenderCommandProcessorTask::PlayCommand(GraphicsCommandRing *ring)
{
    int rect[4];
    unsigned cmd = Read<unsigned>(ring);
    switch (cmd)
    {
    case CmdBeginScene: {
        wrappedDriver->BeginScene();
        break;
    }
    case CmdEndScene: {
        wrappedDriver->EndScene();
        break;
    }
    case CmdPresent: {
        wrappedDriver->Present();
        break;
    }
    case CmdClear: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->Clear(a0);
        break;
    }
    case CmdSetScissorRect: {
        rect[0] = Read<unsigned>(ring);
        rect[1] = Read<unsigned>(ring);
        rect[2] = Read<unsigned>(ring);
        rect[3] = Read<unsigned>(ring);
        wrappedDriver->SetScissorRect((const tagRECT *)rect);
        break;
    }
    case CmdUnbindRenderTarget: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->UnbindRenderTarget(a0);
        break;
    }
    case CmdBindSwapSurface: {
        Graphics::SwapChain *a0 = Read<Graphics::SwapChain *>(ring);
        wrappedDriver->BindSwapSurface(a0);
        break;
    }
    case CmdPresentSurface: {
        Graphics::SwapChain *a0 = Read<Graphics::SwapChain *>(ring);
        wrappedDriver->PresentSurface(a0);
        break;
    }
    case CmdPresentSurfaceRect: {
        Graphics::SwapChain *a0 = Read<Graphics::SwapChain *>(ring);
        int a1 = Read<int>(ring);
        int a2 = Read<int>(ring);
        int a3 = Read<int>(ring);
        int a4 = Read<int>(ring);
        HWND__ *a5 = Read<HWND__ *>(ring);
        wrappedDriver->PresentSurfaceRect(a0, a1, a2, a3, a4, a5);
        break;
    }
    case CmdSetRenderTargetTexture: {
        Graphics::RenderTarget *a0 = Read<Graphics::RenderTarget *>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        a0->BindAsRenderTarget((int)a1, a2 != 0, a3 != 0);
        break;
    }
    case CmdApplyViewport: {
        Graphics::IViewport *a0 = Read<Graphics::IViewport *>(ring);
        wrappedDriver->ApplyViewport(a0);
        break;
    }
    case CmdSetVertexShader: {
        Graphics::Shader *a0 = Read<Graphics::Shader *>(ring);
        wrappedDriver->SetVertexShader(a0);
        break;
    }
    case CmdSetPixelShader: {
        Graphics::Shader *a0 = Read<Graphics::Shader *>(ring);
        wrappedDriver->SetPixelShader(a0);
        break;
    }
    case CmdSetRenderState: {
        int a0 = Read<int>(ring);
        wrappedDriver->SetRenderState(a0 & 255, (a0 >> 8) & 255);
        break;
    }
    case CmdSetSamplerState: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        wrappedDriver->SetSamplerState((unsigned char)a0, (a0 >> 8) & 255, a1);
        break;
    }
    case CmdSetTexture: {
        Graphics::TextureInternal * a0 = Read<Graphics::TextureInternal *>(ring);
        unsigned a1 = Read<unsigned>(ring);
        wrappedDriver->SetTexture(a0, (int)a1);
        break;
    }
    case CmdDrawBatch: {
        Graphics::Batch * a0 = Read<Graphics::Batch *>(ring);
        const D3DDriver::VertexStreamBinding *a1 = Read<const D3DDriver::VertexStreamBinding *>(ring);
        Graphics::IndexRenderStream * a2 = Read<Graphics::IndexRenderStream *>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        wrappedDriver->DrawBatch(a0, (int)a3, (int)a4, a1, a2);
        break;
    }
    case CmdDrawBatchIndexedRange: {
        Graphics::Batch *a0 = Read<Graphics::Batch *>(ring);
        const D3DDriver::VertexStreamBinding *a1 = Read<const D3DDriver::VertexStreamBinding *>(ring);
        Graphics::IndexRenderStream *a2 = Read<Graphics::IndexRenderStream *>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        unsigned a6 = Read<unsigned>(ring);
        unsigned a7 = Read<unsigned>(ring);
        unsigned a8 = Read<unsigned>(ring);
        unsigned a9 = Read<unsigned>(ring);
        wrappedDriver->DrawBatchIndexedRange(a0, (int)a3, (int)a4, (int)a5, (int)a6, (int)a7, (int)a8, (int)a9,
                                             a1, a2);
        break;
    }
    case CmdDrawBatchRange: {
        Graphics::Batch * a0 = Read<Graphics::Batch *>(ring);
        const D3DDriver::VertexStreamBinding *a1 = Read<const D3DDriver::VertexStreamBinding *>(ring);
        Graphics::IndexRenderStream * a2 = Read<Graphics::IndexRenderStream *>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        unsigned a6 = Read<unsigned>(ring);
        wrappedDriver->DrawBatchRange(a0, (int)a3, (int)a4, (int)a5, (int)a6, a1, a2);
        break;
    }
    case CmdCopyBackBufferToSurface: {
        Graphics::RenderTarget *a0 = Read<Graphics::RenderTarget *>(ring);
        int a1 = Read<int>(ring);
        wrappedDriver->CopyBackBufferToSurface(a0, a1);
        break;
    }
    case CmdStretchRect: {
        Graphics::RenderTarget *a0 = Read<Graphics::RenderTarget *>(ring);
        Graphics::RenderTarget *a1 = Read<Graphics::RenderTarget *>(ring);
        const tagRECT *a2 = Read<const tagRECT *>(ring);
        const tagRECT *a3 = Read<const tagRECT *>(ring);
        int a4 = Read<int>(ring);
        wrappedDriver->StretchRect(a0, a1, a2, a3, a4);
        break;
    }
    case CmdSetClearColor: {
        float a = Read<float>(ring);
        float b = Read<float>(ring);
        float c = Read<float>(ring);
        float d = Read<float>(ring);
        wrappedDriver->SetClearColor(a, b, c, d);
        break;
    }
    case CmdSetClearDepth: {
        float a = Read<float>(ring);
        wrappedDriver->SetClearDepth(a);
        break;
    }
    case CmdSetClearStencil: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetClearStencil(a0);
        break;
    }
    case CmdSetShaderParameterFloat4: {
        Graphics::PixelShader *a0 = Read<Graphics::PixelShader *>(ring);
        D3DDriver::ShaderParameter *a1 = Read<D3DDriver::ShaderParameter *>(ring);
        Graphics::CommandVector v;
        v.x = Read<float>(ring);
        v.y = Read<float>(ring);
        v.z = Read<float>(ring);
        v.w = Read<float>(ring);
        a0->SetParameterVector2(a1, &v.x);
        break;
    }
    case CmdSetShaderParameterBool: {
        Graphics::PixelShader *a0 = Read<Graphics::PixelShader *>(ring);
        D3DDriver::ShaderParameter *a1 = Read<D3DDriver::ShaderParameter *>(ring);
        unsigned a2 = Read<unsigned>(ring);
        a0->SetParameterBool(a1, a2 != 0);
        break;
    }
    case CmdSetShaderParameterData: {
        Graphics::PixelShader *a0 = Read<Graphics::PixelShader *>(ring);
        D3DDriver::ShaderParameter *a1 = Read<D3DDriver::ShaderParameter *>(ring);
        unsigned a2 = Read<unsigned>(ring);
        a0->SetParameterData(a1, ring->readCursor, a2);
        ring->SkipBytes(a2);
        break;
    }
    case CmdSetShaderConstants: {
        unsigned a0 = Read<unsigned>(ring);
        void *a1 = Read<void *>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        bool a4 = Read<unsigned>(ring) != 0;
        if (a3)
        {
            if (a4)
                wrappedDriver->SetVertexShaderConstantsFloat((int)a0, (const float *)a1, (int)a2);
            else
                wrappedDriver->SetVertexShaderConstantsInt((int)a0, (int *)a1, (int)a2);
        }
        else
        {
            if (a4)
                wrappedDriver->SetPixelShaderConstantsFloat((int)a0, (const float *)a1, (int)a2);
            else
                wrappedDriver->SetPixelShaderConstantsInt((int)a0, (int *)a1, (int)a2);
        }
        break;
    }
    case CmdDestroySwapChain: {
        Graphics::SwapChain *a0 = Read<Graphics::SwapChain *>(ring);
        wrappedDriver->DestroySwapChain(a0);
        break;
    }
    case CmdDestroyViewport: {
        Graphics::IViewport *a0 = Read<Graphics::IViewport *>(ring);
        wrappedDriver->DestroyViewport(a0);
        break;
    }
    case CmdDestroyStream: {
        Graphics::RenderStream *a0 = Read<Graphics::RenderStream *>(ring);
        wrappedDriver->DestroyStream(a0);
        break;
    }
    case CmdDestroyBatch: {
        Graphics::Batch *a0 = Read<Graphics::Batch *>(ring);
        wrappedDriver->DestroyBatch(a0);
        break;
    }
    case CmdDestroyShader: {
        Graphics::Shader *a0 = Read<Graphics::Shader *>(ring);
        wrappedDriver->DestroyShader(a0);
        break;
    }
    case CmdDestroyTexture: {
        Graphics::TextureInternal * a0 = Read<Graphics::TextureInternal *>(ring);
        wrappedDriver->DestroyTexture(a0);
        break;
    }
    case CmdDestroyRenderTarget: {
        Graphics::RenderTarget *a0 = Read<Graphics::RenderTarget *>(ring);
        wrappedDriver->DestroyRenderTarget(a0);
        break;
    }
    case CmdDestroyFontGlyphBatch: {
        GraphicsStructures::FontGlyphBatch *a0 = Read<GraphicsStructures::FontGlyphBatch *>(ring);
        wrappedDriver->DestroyFontGlyphBatch(a0);
        break;
    }
    case CmdUnlockBuffer: {
        Graphics::RenderStream *buf = Read<Graphics::RenderStream *>(ring);
        unsigned offset = Read<unsigned>(ring);
        unsigned size = Read<unsigned>(ring);
        unsigned flags = Read<unsigned>(ring);
        char *src = buf->GetShadowCopy() + offset;
        void *dst = buf->Lock(offset, size, flags);
        memcpy(dst, src, size);
        buf->Unlock();
        buf->lockState.shadowCopyStale = false;
        break;
    }
    case CmdUploadTextureLevel: {
        Graphics::Texture2D *tex = (Graphics::Texture2D *)Read<unsigned>(ring);
        unsigned level = Read<unsigned>(ring);
        rect[0] = Read<unsigned>(ring);
        rect[2] = Read<unsigned>(ring);
        rect[3] = Read<unsigned>(ring);
        rect[1] = Read<unsigned>(ring);
        unsigned flags = Read<unsigned>(ring);
        unsigned size = Read<unsigned>(ring);
        Graphics::LockedRect dst;
        tex->LockLevel(level, rect, &dst, flags);
        Graphics::LockedRect src;
        tex->LockMutex();
        tex->GetDynamicData(0, rect, &src);
        memcpy(dst.bits, src.bits, size);
        tex->UnlockMutex();
        tex->UnlockLevel(level);
        break;
    }
    case CmdSetGammaRamp: {
        unsigned short *a0 = Read<unsigned short *>(ring);
        wrappedDriver->SetGammaRamp(a0, a0 + 0x100, a0 + 0x200);
        ::operator delete(a0);
        break;
    }
    case CmdSaveToFile: {
        Graphics::SwapChain *obj = Read<Graphics::SwapChain *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, 1024);
        ring->readCursor += 1024 / 4;
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        ECFileAccess::ImageTextInfo *info = Read<ECFileAccess::ImageTextInfo *>(ring);
        unsigned a7 = Read<unsigned>(ring);
        Graphics::Rect rect;
        rect.x = a2;
        rect.y = a3;
        rect.width = a4;
        rect.height = a5;
        obj->SaveToFile(path, a0, a1, rect, info, a7 != 0, -1);
        break;
    }
    case CmdSaveToFileOther: {
        Graphics::RenderTarget *obj = Read<Graphics::RenderTarget *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, 1024);
        ring->readCursor += 1024 / 4;
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        ECFileAccess::ImageTextInfo *info = Read<ECFileAccess::ImageTextInfo *>(ring);
        Graphics::Rect rect;
        rect.x = a1;
        rect.y = a2;
        rect.width = a3;
        rect.height = a4;
        obj->SaveToFile(path, a0, rect, info);
        break;
    }
    }
    InterlockedDecrement(&ring->pendingCommands);
}

// FUNCTION: 0x00A1F980
int Renderer::RenderCommandProcessorTask::Execute(float unused)
{
    if (GetCurrentThreadId() != g_renderThreadId)
        return 3;
    GraphicsCommandRing *ring = this->threadedDriver->commandRing;
    if (ring->pendingCommands <= 0)
        Multithreading::Yield();
    while (ring->pendingCommands > 0)
    {
        this->PlayCommand(ring);
    }
    int result = 2;
    Multithreading::ThreadManager *tm = Multithreading::ThreadManager::Get();
    if (tm->IsShuttingDown())
        result = 3;
    return result;
}
