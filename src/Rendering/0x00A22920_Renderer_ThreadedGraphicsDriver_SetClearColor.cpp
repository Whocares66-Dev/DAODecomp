#include <windows.h>

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned int g_renderThreadId;

namespace Renderer {

class GraphicsCommandRing {
public:
    char pad0[0x600000];
    void* writeCursor;
    char pad1[8];
    int freeBytes;
    int pendingCommands;
};

class ThreadedGraphicsDriver {
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot0A(); virtual void slot0B();
    virtual void slot0C(); virtual void slot0D(); virtual void slot0E(); virtual void slot0F();
    virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13();
    virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot1A(); virtual void slot1B();
    virtual void slot1C(); virtual void slot1D(); virtual void slot1E(); virtual void slot1F();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26();
    virtual void DestroyBatch(void* batch);
    virtual void slot28(); virtual void slot29(); virtual void slot2A(); virtual void slot2B();
    virtual void slot2C(); virtual void slot2D(); virtual void slot2E(); virtual void slot2F();
    virtual void DestroyShader(void* shader);
    virtual void slot31(); virtual void slot32(); virtual void slot33();
    virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
    virtual void slot38(); virtual void slot39(); virtual void slot3A(); virtual void slot3B();
    virtual void slot3C(); virtual void slot3D(); virtual void slot3E();
    virtual void* GetWrappedDriver();

    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void Clear(unsigned int flags);
    void SetRenderState(unsigned int state, unsigned int value);
    void SetTexture(void* texture, int stage);
    void SetShaderParameterBool(void* param, int index, bool value);
    void SetClearDepth(float z);
    void SetShaderParameterFloat4(void* param, int index, float* data);
    void SetClearColor(float r, float g, float b, float a);
};

}

// FUNCTION: 0x00A22920
void Renderer::ThreadedGraphicsDriver::SetClearColor(float r, float g, float b, float a)
{
    typedef void (__thiscall *SlotFn)(void*, float, float, float, float);
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[12];
        f(d, r, g, b, a);
        return;
    }
    Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes += -0x14;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes += -0x14;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x13;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = r;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = g;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = b;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = a;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
