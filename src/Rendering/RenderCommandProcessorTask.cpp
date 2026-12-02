// The original translation unit of the object 0x00A1ECB0..0x00A1FA00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/GraphicsCommandRing.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "D3DDriver/D3DPixelShader.h"

template <class T> __forceinline T Read(Renderer::GraphicsCommandRing *r)
{
    T value = *(T *)r->readCursor;
    r->readCursor = (char *)r->readCursor + sizeof(T);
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
    this->readCursor = (void *)((int)this->readCursor + pad + byteCount);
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
    ring->readCursor = ring;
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
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->BindSwapSurface((void *)a0);
        break;
    }
    case CmdPresentSurface: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->PresentSurface((void *)a0);
        break;
    }
    case CmdPresentSurfaceRect: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        wrappedDriver->PresentSurfaceRect((void *)a0, (int)a1, (int)a2, (int)a3, (int)a4, (int)a5);
        break;
    }
    case CmdSetRenderTargetTexture: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        ((void(__thiscall *)(void *, unsigned, bool, bool))(*(void ***)a0)[3])((void *)a0, a1, a2 != 0, a3 != 0);
        break;
    }
    case CmdApplyViewport: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->ApplyViewport((void *)a0);
        break;
    }
    case CmdSetVertexShader: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetVertexShader((void *)a0);
        break;
    }
    case CmdSetPixelShader: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetPixelShader((void *)a0);
        break;
    }
    case CmdSetRenderState: {
        int a0 = Read<int>(ring);
        ((void(__thiscall *)(Graphics::GraphicsDriver *, int, unsigned))(*(void ***)wrappedDriver)[0x9c / 4])(
            wrappedDriver, a0 & 255, (a0 >> 8) & 255);
        break;
    }
    case CmdSetSamplerState: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        ((void(__thiscall *)(Graphics::GraphicsDriver *, unsigned, unsigned, unsigned))(
            *(void ***)wrappedDriver)[0xa4 / 4])(wrappedDriver, a0 & 255, (a0 >> 8) & 255, a1);
        break;
    }
    case CmdSetTexture: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        wrappedDriver->SetTexture((void *)a0, (int)a1);
        break;
    }
    case CmdDrawBatch: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        wrappedDriver->DrawBatch((Graphics::Batch *)a0, (int)a3, (int)a4, (int)a1, (int)a2);
        break;
    }
    case CmdDrawBatchIndexedRange: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        unsigned a6 = Read<unsigned>(ring);
        unsigned a7 = Read<unsigned>(ring);
        unsigned a8 = Read<unsigned>(ring);
        unsigned a9 = Read<unsigned>(ring);
        wrappedDriver->DrawBatchIndexedRange((int)a0, (int)a3, (int)a4, (int)a5, (int)a6, (int)a7, (int)a8, (int)a9,
                                             (int)a1, (int)a2);
        break;
    }
    case CmdDrawBatchRange: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        unsigned a6 = Read<unsigned>(ring);
        wrappedDriver->DrawBatchRange((Graphics::Batch *)a0, (int)a3, (int)a4, (int)a5, (int)a6, (int)a1, (int)a2);
        break;
    }
    case CmdCopyBackBufferToSurface: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        wrappedDriver->CopyBackBufferToSurface((void *)a0, (int)a1);
        break;
    }
    case CmdStretchRect: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        wrappedDriver->StretchRect((void *)a0, (void *)a1, (const tagRECT *)a2, (const tagRECT *)a3, (int)a4);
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
        unsigned a1 = Read<unsigned>(ring);
        Graphics::CommandVector v;
        v.x = Read<float>(ring);
        v.y = Read<float>(ring);
        v.z = Read<float>(ring);
        v.w = Read<float>(ring);
        a0->SetParameterVector2(a1, &v.x);
        break;
    }
    case CmdSetShaderParameterBool: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        ((void(__thiscall *)(void *, unsigned, bool))(*(void ***)a0)[4])((void *)a0, a1, a2 != 0);
        break;
    }
    case CmdSetShaderParameterData: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        ((void(__thiscall *)(void *, unsigned, void *, unsigned))(*(void ***)a0)[3])((void *)a0, a1, ring->readCursor,
                                                                                     a2);
        ring->SkipBytes(a2);
        break;
    }
    case CmdSetShaderConstants: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        bool a4 = Read<unsigned>(ring) != 0;
        if (a3)
        {
            if (a4)
                wrappedDriver->SetVertexShaderConstantsFloat((int)a0, (void *)a1, (int)a2);
            else
                wrappedDriver->SetVertexShaderConstantsInt((int)a0, (void *)a1, (int)a2);
        }
        else
        {
            if (a4)
                wrappedDriver->SetPixelShaderConstantsFloat((int)a0, (void *)a1, (int)a2);
            else
                wrappedDriver->SetPixelShaderConstantsInt((int)a0, (void *)a1, (int)a2);
        }
        break;
    }
    case CmdDestroySwapChain: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroySwapChain((Graphics::SwapChain *)a0);
        break;
    }
    case CmdDestroyViewport: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyViewport((Graphics::IViewport *)a0);
        break;
    }
    case CmdDestroyStream: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyStream((Graphics::RenderStream *)a0);
        break;
    }
    case CmdDestroyBatch: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyBatch((Graphics::Batch *)a0);
        break;
    }
    case CmdDestroyShader: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyShader((void *)a0);
        break;
    }
    case CmdDestroyTexture: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyTexture((void *)a0);
        break;
    }
    case CmdDestroyRenderTarget: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyRenderTarget((Graphics::RenderTarget *)a0);
        break;
    }
    case CmdDestroyFontGlyphBatch: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyFontGlyphBatch((void *)a0);
        break;
    }
    case CmdUnlockBuffer: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        void *buf = (void *)a0;
        char *src = ((char *(__thiscall *)(void *))(*(void ***)buf)[6])(buf) + a1;
        void *dst = ((void *(__thiscall *)(void *, unsigned, unsigned, unsigned))(*(void ***)buf)[2])(buf, a1, a2, a3);
        memcpy(dst, src, a2);
        ((void(__thiscall *)(void *))(*(void ***)buf)[3])(buf);
        *((char *)buf + 0x18) = 0;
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
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetGammaRamp((const int *)a0, (const int *)(a0 + 0x200), (const int *)(a0 + 0x400));
        ECMemory::Free((void *)a0);
        break;
    }
    case CmdSaveToFile: {
        Graphics::SwapChain *obj = Read<Graphics::SwapChain *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, 1024);
        ring->readCursor = (char *)ring->readCursor + 1024;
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
        ring->readCursor = (char *)ring->readCursor + 1024;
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
    InterlockedDecrement((long *)&ring->pendingCommands);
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
