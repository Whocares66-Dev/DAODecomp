// Candidate for 0x00456000 Renderer::BindMainRenderTarget.

namespace D3DDriver {

class D3DDevice {
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36(); virtual void unkSlot37();
    virtual void unkSlot38(); virtual void unkSlot39(); virtual void unkSlot3A(); virtual void unkSlot3B();
    virtual void unkSlot3C(); virtual void unkSlot3D(); virtual void unkSlot3E(); virtual void unkSlot3F();
    virtual void unkSlot40(); virtual void unkSlot41(); virtual void unkSlot42(); virtual void unkSlot43();
    virtual void SetUnk44(int value);
};

class D3DGraphicsDriverManager {
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06();
    virtual D3DDevice* GetDevice();

    static D3DGraphicsDriverManager* Get();
};

}

class Renderer {
public:
    class RenderTarget {
    public:
        int pad0[0x10 / 4];
        int handle;   // 0x10
    };

    static void SetRenderTarget(void* target, int slot);
    static void BindMainRenderTarget(unsigned char flag);
};

extern Renderer::RenderTarget* g_mainRenderTarget;

// FUNCTION: 0x00456000
void __cdecl Renderer::BindMainRenderTarget(unsigned char flag)
{
    SetRenderTarget(g_mainRenderTarget, 0);
    if (flag != 0) {
        int handle = g_mainRenderTarget->handle;
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        D3DDriver::D3DDevice* dev = mgr->GetDevice();
        dev->SetUnk44(handle);
    }
}
