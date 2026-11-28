#include "Renderer/RenderCommandProcessorTask.h"

template <class T> __forceinline T Read(Renderer::GraphicsCommandRing *r)
{
    T value = *(T *)r->readCursor;
    r->readCursor = (char *)r->readCursor + sizeof(T);
    return value;
}

struct ShaderVectorSlot
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void SetVector(unsigned, const float *);
};
struct SwapChainSaveSlot
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void SaveToFile(const wchar_t *, unsigned, unsigned, Graphics::Rect, unsigned, bool, int) = 0;
};
struct RenderTargetSaveSlot
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void SaveToFile(const wchar_t *, unsigned, Graphics::Rect, unsigned) = 0;
};

extern unsigned int g_renderThreadId;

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
    case 0: {
        wrappedDriver->BeginScene();
        break;
    }
    case 1: {
        wrappedDriver->EndScene();
        break;
    }
    case 2: {
        wrappedDriver->Present();
        break;
    }
    case 3: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->Clear(a0);
        break;
    }
    case 4: {
        rect[0] = Read<unsigned>(ring);
        rect[1] = Read<unsigned>(ring);
        rect[2] = Read<unsigned>(ring);
        rect[3] = Read<unsigned>(ring);
        wrappedDriver->SetScissorRect((const tagRECT *)rect);
        break;
    }
    case 5: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->UnbindRenderTarget(a0);
        break;
    }
    case 6: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->BindSwapSurface((void *)a0);
        break;
    }
    case 7: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->PresentSurface((void *)a0);
        break;
    }
    case 8: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        wrappedDriver->PresentSurfaceRect((void *)a0, (int)a1, (int)a2, (int)a3, (int)a4, (int)a5);
        break;
    }
    case 9: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        ((void(__thiscall *)(void *, unsigned, bool, bool))(*(void ***)a0)[3])((void *)a0, a1, a2 != 0, a3 != 0);
        break;
    }
    case 10: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->ApplyViewport((void *)a0);
        break;
    }
    case 11: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetVertexShader((void *)a0);
        break;
    }
    case 12: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetPixelShader((void *)a0);
        break;
    }
    case 13: {
        int a0 = Read<int>(ring);
        ((void(__thiscall *)(Graphics::GraphicsDriver *, int, unsigned))(*(void ***)wrappedDriver)[0x9c / 4])(
            wrappedDriver, a0 & 255, (a0 >> 8) & 255);
        break;
    }
    case 14: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        ((void(__thiscall *)(Graphics::GraphicsDriver *, unsigned, unsigned, unsigned))(
            *(void ***)wrappedDriver)[0xa4 / 4])(wrappedDriver, a0 & 255, (a0 >> 8) & 255, a1);
        break;
    }
    case 15: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        wrappedDriver->SetTexture((void *)a0, (int)a1);
        break;
    }
    case 17: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        wrappedDriver->DrawBatch((Graphics::Batch *)a0, (int)a3, (int)a4, (int)a1, (int)a2);
        break;
    }
    case 35: {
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
    case 18: {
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
    case 16: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        wrappedDriver->CopyBackBufferToSurface((void *)a0, (int)a1);
        break;
    }
    case 33: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        wrappedDriver->StretchRect((void *)a0, (void *)a1, (const tagRECT *)a2, (const tagRECT *)a3, (int)a4);
        break;
    }
    case 19: {
        float a = Read<float>(ring);
        float b = Read<float>(ring);
        float c = Read<float>(ring);
        float d = Read<float>(ring);
        wrappedDriver->SetClearColor(a, b, c, d);
        break;
    }
    case 20: {
        float a = Read<float>(ring);
        wrappedDriver->SetClearDepth(a);
        break;
    }
    case 21: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetClearStencil(a0);
        break;
    }
    case 24: {
        ShaderVectorSlot *a0 = Read<ShaderVectorSlot *>(ring);
        unsigned a1 = Read<unsigned>(ring);
        Graphics::CommandVector v;
        v.x = Read<float>(ring);
        v.y = Read<float>(ring);
        v.z = Read<float>(ring);
        v.w = Read<float>(ring);
        a0->SetVector(a1, &v.x);
        break;
    }
    case 34: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        ((void(__thiscall *)(void *, unsigned, bool))(*(void ***)a0)[4])((void *)a0, a1, a2 != 0);
        break;
    }
    case 22: {
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        ((void(__thiscall *)(void *, unsigned, void *, unsigned))(*(void ***)a0)[3])((void *)a0, a1, ring->readCursor,
                                                                                     a2);
        ring->SkipBytes(a2);
        break;
    }
    case 23: {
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
    case 25: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroySwapChain((Graphics::SwapChain *)a0);
        break;
    }
    case 26: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyViewport((Graphics::IViewport *)a0);
        break;
    }
    case 27: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyStream((Graphics::RenderStream *)a0);
        break;
    }
    case 28: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyBatch((Graphics::Batch *)a0);
        break;
    }
    case 29: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyShader((void *)a0);
        break;
    }
    case 30: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyTexture((void *)a0);
        break;
    }
    case 31: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyRenderTarget((Graphics::RenderTarget *)a0);
        break;
    }
    case 32: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->DestroyFontGlyphBatch((void *)a0);
        break;
    }
    case 38: {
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
    case 37: {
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
    case 36: {
        unsigned a0 = Read<unsigned>(ring);
        wrappedDriver->SetGammaRamp((const int *)a0, (const int *)(a0 + 0x200), (const int *)(a0 + 0x400));
        ECMemory::Free((void *)a0);
        break;
    }
    case 39: {
        SwapChainSaveSlot *obj = Read<SwapChainSaveSlot *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, 1024);
        ring->readCursor = (char *)ring->readCursor + 1024;
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        unsigned a6 = Read<unsigned>(ring);
        unsigned a7 = Read<unsigned>(ring);
        Graphics::Rect rect;
        rect.x = a2;
        rect.y = a3;
        rect.z = a4;
        rect.w = a5;
        obj->SaveToFile(path, a0, a1, rect, a6, a7 != 0, -1);
        break;
    }
    case 40: {
        RenderTargetSaveSlot *obj = Read<RenderTargetSaveSlot *>(ring);
        wchar_t path[512];
        memcpy(path, ring->readCursor, 1024);
        ring->readCursor = (char *)ring->readCursor + 1024;
        unsigned a0 = Read<unsigned>(ring);
        unsigned a1 = Read<unsigned>(ring);
        unsigned a2 = Read<unsigned>(ring);
        unsigned a3 = Read<unsigned>(ring);
        unsigned a4 = Read<unsigned>(ring);
        unsigned a5 = Read<unsigned>(ring);
        Graphics::Rect rect;
        rect.x = a1;
        rect.y = a2;
        rect.z = a3;
        rect.w = a4;
        obj->SaveToFile(path, a0, rect, a5);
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
