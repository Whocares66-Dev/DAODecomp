// The original translation unit of the object 0x00A1ECB0..0x00A1FA00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/GraphicsCommandRing.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "Graphics/Shader.h"
#include "Graphics/RenderStream.h"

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
        Multithreading::ThreadManager *threadManager = Multithreading::ThreadManager::Get();
        if (threadManager->IsShuttingDown())
            return;
        Multithreading::Yield();
    }
    ring->readCursor = ring->commandBuffer;
    ring->writeCursor = ring->commandBuffer;
    ring->freeBytes = sizeof(ring->commandBuffer);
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
    RECT rect;
    unsigned command = Read<unsigned>(ring);
    switch (command)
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
        unsigned flags = Read<unsigned>(ring);
        wrappedDriver->Clear(flags);
        break;
    }
    case CmdSetScissorRect: {
        rect.left = Read<int>(ring);
        rect.top = Read<int>(ring);
        rect.right = Read<int>(ring);
        rect.bottom = Read<int>(ring);
        wrappedDriver->SetScissorRect(&rect);
        break;
    }
    case CmdUnbindRenderTarget: {
        unsigned index = Read<unsigned>(ring);
        wrappedDriver->UnbindRenderTarget(index);
        break;
    }
    case CmdBindSwapSurface: {
        Graphics::SwapChain *swapChain = Read<Graphics::SwapChain *>(ring);
        wrappedDriver->BindSwapSurface(swapChain);
        break;
    }
    case CmdPresentSurface: {
        Graphics::SwapChain *swapChain = Read<Graphics::SwapChain *>(ring);
        wrappedDriver->PresentSurface(swapChain);
        break;
    }
    case CmdPresentSurfaceRect: {
        Graphics::SwapChain *swapChain = Read<Graphics::SwapChain *>(ring);
        int left = Read<int>(ring);
        int right = Read<int>(ring);
        int top = Read<int>(ring);
        int bottom = Read<int>(ring);
        HWND window = Read<HWND>(ring);
        wrappedDriver->PresentSurfaceRect(swapChain, left, right, top, bottom, window);
        break;
    }
    case CmdSetRenderTargetTexture: {
        Graphics::RenderTarget *target = Read<Graphics::RenderTarget *>(ring);
        int index = Read<int>(ring);
        bool color = Read<unsigned>(ring) != 0;
        bool depth = Read<unsigned>(ring) != 0;
        target->BindAsRenderTarget(index, color, depth);
        break;
    }
    case CmdApplyViewport: {
        Graphics::IViewport *viewport = Read<Graphics::IViewport *>(ring);
        wrappedDriver->ApplyViewport(viewport);
        break;
    }
    case CmdSetVertexShader: {
        Graphics::Shader *shader = Read<Graphics::Shader *>(ring);
        wrappedDriver->SetVertexShader(shader);
        break;
    }
    case CmdSetPixelShader: {
        Graphics::Shader *shader = Read<Graphics::Shader *>(ring);
        wrappedDriver->SetPixelShader(shader);
        break;
    }
    case CmdSetRenderState: {
        int packedState = Read<int>(ring);
        wrappedDriver->SetRenderState(packedState & 255, (packedState >> 8) & 255);
        break;
    }
    case CmdSetSamplerState: {
        unsigned packedState = Read<unsigned>(ring);
        int value = Read<int>(ring);
        wrappedDriver->SetSamplerState(static_cast<unsigned char>(packedState), (packedState >> 8) & 255, value);
        break;
    }
    case CmdSetTexture: {
        Graphics::TextureInternal *texture = Read<Graphics::TextureInternal *>(ring);
        int stage = Read<int>(ring);
        wrappedDriver->SetTexture(texture, stage);
        break;
    }
    case CmdDrawBatch: {
        Graphics::Batch *batch = Read<Graphics::Batch *>(ring);
        const D3DDriver::VertexStreamBinding *streamBinding = Read<const D3DDriver::VertexStreamBinding *>(ring);
        Graphics::IndexRenderStream *indexStream = Read<Graphics::IndexRenderStream *>(ring);
        int instances = Read<int>(ring);
        int offset = Read<int>(ring);
        wrappedDriver->DrawBatch(batch, instances, offset, streamBinding, indexStream);
        break;
    }
    case CmdDrawBatchIndexedRange: {
        Graphics::Batch *batch = Read<Graphics::Batch *>(ring);
        const D3DDriver::VertexStreamBinding *streamBinding = Read<const D3DDriver::VertexStreamBinding *>(ring);
        Graphics::IndexRenderStream *indexStream = Read<Graphics::IndexRenderStream *>(ring);
        int baseVertexIndex = Read<int>(ring);
        int minVertexIndex = Read<int>(ring);
        int vertexCount = Read<int>(ring);
        int startIndex = Read<int>(ring);
        int primitiveCount = Read<int>(ring);
        int instances = Read<int>(ring);
        int offset = Read<int>(ring);
        wrappedDriver->DrawBatchIndexedRange(batch, baseVertexIndex, minVertexIndex, vertexCount, startIndex,
                                             primitiveCount, instances, offset, streamBinding, indexStream);
        break;
    }
    case CmdDrawBatchRange: {
        Graphics::Batch *batch = Read<Graphics::Batch *>(ring);
        const D3DDriver::VertexStreamBinding *streamBinding = Read<const D3DDriver::VertexStreamBinding *>(ring);
        Graphics::IndexRenderStream *indexStream = Read<Graphics::IndexRenderStream *>(ring);
        int startVertex = Read<int>(ring);
        int primitiveCount = Read<int>(ring);
        int instances = Read<int>(ring);
        int offset = Read<int>(ring);
        wrappedDriver->DrawBatchRange(batch, startVertex, primitiveCount, instances, offset, streamBinding,
                                      indexStream);
        break;
    }
    case CmdCopyBackBufferToSurface: {
        Graphics::RenderTarget *target = Read<Graphics::RenderTarget *>(ring);
        int index = Read<int>(ring);
        wrappedDriver->CopyBackBufferToSurface(target, index);
        break;
    }
    case CmdStretchRect: {
        Graphics::RenderTarget *source = Read<Graphics::RenderTarget *>(ring);
        Graphics::RenderTarget *destination = Read<Graphics::RenderTarget *>(ring);
        const RECT *sourceRect = Read<const RECT *>(ring);
        const RECT *destinationRect = Read<const RECT *>(ring);
        int filter = Read<int>(ring);
        wrappedDriver->StretchRect(source, destination, sourceRect, destinationRect, filter);
        break;
    }
    case CmdSetClearColor: {
        float red = Read<float>(ring);
        float green = Read<float>(ring);
        float blue = Read<float>(ring);
        float alpha = Read<float>(ring);
        wrappedDriver->SetClearColor(red, green, blue, alpha);
        break;
    }
    case CmdSetClearDepth: {
        float depth = Read<float>(ring);
        wrappedDriver->SetClearDepth(depth);
        break;
    }
    case CmdSetClearStencil: {
        unsigned stencil = Read<unsigned>(ring);
        wrappedDriver->SetClearStencil(stencil);
        break;
    }
    case CmdSetShaderParameterFloat4: {
        Graphics::Shader *shader = Read<Graphics::Shader *>(ring);
        D3DDriver::ShaderParameter *parameter = Read<D3DDriver::ShaderParameter *>(ring);
        Graphics::CommandVector value;
        value.x = Read<float>(ring);
        value.y = Read<float>(ring);
        value.z = Read<float>(ring);
        value.w = Read<float>(ring);
        shader->SetParameterVector2(parameter, &value.x);
        break;
    }
    case CmdSetShaderParameterBool: {
        Graphics::Shader *shader = Read<Graphics::Shader *>(ring);
        D3DDriver::ShaderParameter *parameter = Read<D3DDriver::ShaderParameter *>(ring);
        bool value = Read<unsigned>(ring) != 0;
        shader->SetParameterBool(parameter, value);
        break;
    }
    case CmdSetShaderParameterData: {
        Graphics::Shader *shader = Read<Graphics::Shader *>(ring);
        D3DDriver::ShaderParameter *parameter = Read<D3DDriver::ShaderParameter *>(ring);
        unsigned size = Read<unsigned>(ring);
        shader->SetParameterData(parameter, ring->readCursor, size);
        ring->SkipBytes(size);
        break;
    }
    case CmdSetShaderConstants: {
        int startRegister = Read<int>(ring);
        void *data = Read<void *>(ring);
        int count = Read<int>(ring);
        bool isVertexShader = Read<unsigned>(ring) != 0;
        bool isFloat = Read<unsigned>(ring) != 0;
        if (isVertexShader)
        {
            if (isFloat)
                wrappedDriver->SetVertexShaderConstantsFloat(startRegister, static_cast<const float *>(data), count);
            else
                wrappedDriver->SetVertexShaderConstantsInt(startRegister, static_cast<int *>(data), count);
        }
        else
        {
            if (isFloat)
                wrappedDriver->SetPixelShaderConstantsFloat(startRegister, static_cast<const float *>(data), count);
            else
                wrappedDriver->SetPixelShaderConstantsInt(startRegister, static_cast<int *>(data), count);
        }
        break;
    }
    case CmdDestroySwapChain: {
        Graphics::SwapChain *swapChain = Read<Graphics::SwapChain *>(ring);
        wrappedDriver->DestroySwapChain(swapChain);
        break;
    }
    case CmdDestroyViewport: {
        Graphics::IViewport *viewport = Read<Graphics::IViewport *>(ring);
        wrappedDriver->DestroyViewport(viewport);
        break;
    }
    case CmdDestroyStream: {
        Graphics::RenderStream *stream = Read<Graphics::RenderStream *>(ring);
        wrappedDriver->DestroyStream(stream);
        break;
    }
    case CmdDestroyBatch: {
        Graphics::Batch *batch = Read<Graphics::Batch *>(ring);
        wrappedDriver->DestroyBatch(batch);
        break;
    }
    case CmdDestroyShader: {
        Graphics::Shader *shader = Read<Graphics::Shader *>(ring);
        wrappedDriver->DestroyShader(shader);
        break;
    }
    case CmdDestroyTexture: {
        Graphics::TextureInternal *texture = Read<Graphics::TextureInternal *>(ring);
        wrappedDriver->DestroyTexture(texture);
        break;
    }
    case CmdDestroyRenderTarget: {
        Graphics::RenderTarget *target = Read<Graphics::RenderTarget *>(ring);
        wrappedDriver->DestroyRenderTarget(target);
        break;
    }
    case CmdDestroyFontGlyphBatch: {
        GraphicsStructures::FontGlyphBatch *batch = Read<GraphicsStructures::FontGlyphBatch *>(ring);
        wrappedDriver->DestroyFontGlyphBatch(batch);
        break;
    }
    case CmdUnlockBuffer: {
        Graphics::RenderStream *stream = Read<Graphics::RenderStream *>(ring);
        unsigned offset = Read<unsigned>(ring);
        unsigned size = Read<unsigned>(ring);
        unsigned flags = Read<unsigned>(ring);
        char *source = stream->GetShadowCopy() + offset;
        void *destination = stream->Lock(offset, size, flags);
        memcpy(destination, source, size);
        stream->Unlock();
        stream->lockState.shadowCopyStale = false;
        break;
    }
    case CmdUploadTextureLevel: {
        Graphics::Texture2D *texture = Read<Graphics::Texture2D *>(ring);
        unsigned level = Read<unsigned>(ring);
        rect.left = Read<int>(ring);
        rect.right = Read<int>(ring);
        rect.bottom = Read<int>(ring);
        rect.top = Read<int>(ring);
        unsigned flags = Read<unsigned>(ring);
        unsigned size = Read<unsigned>(ring);
        Graphics::LockedRect destination;
        texture->LockLevel(level, &rect, &destination, flags);
        Graphics::LockedRect source;
        texture->LockMutex();
        texture->GetDynamicData(0, &rect, &source);
        memcpy(destination.pBits, source.pBits, size);
        texture->UnlockMutex();
        texture->UnlockLevel(level);
        break;
    }
    case CmdSetGammaRamp: {
        unsigned short *ramp = Read<unsigned short *>(ring);
        wrappedDriver->SetGammaRamp(ramp, ramp + 0x100, ramp + 0x200);
        ::operator delete(ramp);
        break;
    }
    case CmdSaveToFile: {
        Graphics::SwapChain *swapChain = Read<Graphics::SwapChain *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, sizeof(path));
        ring->readCursor += sizeof(path) / sizeof(*ring->readCursor);
        int format = Read<int>(ring);
        int mode = Read<int>(ring);
        Graphics::Rect rect;
        rect.x = Read<int>(ring);
        rect.y = Read<int>(ring);
        rect.width = Read<int>(ring);
        rect.height = Read<int>(ring);
        ECFileAccess::ImageTextInfo *info = Read<ECFileAccess::ImageTextInfo *>(ring);
        bool asynchronous = Read<unsigned>(ring) != 0;
        swapChain->SaveToFile(path, format, mode, rect, info, asynchronous, -1);
        break;
    }
    case CmdSaveToFileOther: {
        Graphics::RenderTarget *target = Read<Graphics::RenderTarget *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, sizeof(path));
        ring->readCursor += sizeof(path) / sizeof(*ring->readCursor);
        int format = Read<int>(ring);
        Graphics::Rect rect;
        rect.x = Read<int>(ring);
        rect.y = Read<int>(ring);
        rect.width = Read<int>(ring);
        rect.height = Read<int>(ring);
        ECFileAccess::ImageTextInfo *info = Read<ECFileAccess::ImageTextInfo *>(ring);
        target->SaveToFile(path, format, rect, info);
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
    Multithreading::ThreadManager *threadManager = Multithreading::ThreadManager::Get();
    if (threadManager->IsShuttingDown())
        result = 3;
    return result;
}
