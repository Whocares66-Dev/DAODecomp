#include <windows.h>

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {

class GraphicsCommandRing {
public:
    int pad0[0x600000 / 4];
    void* writeCursor;      // +0x600000
    unsigned int unk600004;
    unsigned int unk600008;
    int freeBytes;          // +0x60000c
    LONG pendingCommands;   // +0x600010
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
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot2A(); virtual void slot2B();
    virtual void slot2C(); virtual void slot2D(); virtual void slot2E(); virtual void slot2F();
    virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33();
    virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
    virtual void slot38(); virtual void slot39(); virtual void slot3A(); virtual void slot3B();
    virtual void slot3C(); virtual void slot3D(); virtual void slot3E();
    virtual void* GetWrappedDriver();

    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void SetSamplerState(unsigned int sampler, unsigned int state, unsigned int value);
};

}

// FUNCTION: 0x00A230E0
void Renderer::ThreadedGraphicsDriver::SetSamplerState(unsigned int sampler, unsigned int state, unsigned int value)
{
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 12;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 12;
    }
    r = commandRing;
    *(int*)r->writeCursor = 14;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int*)r->writeCursor = (unsigned char)sampler | ((unsigned int)(unsigned char)state << 8);
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int*)r->writeCursor = value;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement(&commandRing->pendingCommands);
}
