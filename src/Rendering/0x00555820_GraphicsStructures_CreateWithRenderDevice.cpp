// Candidate for 0x00555820 GraphicsStructures::CreateWithRenderDevice.

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void* GetRenderDevice();
};
}

namespace GraphicsStructures {
void* __cdecl LoadMorph(void* out, void* name, void* device);
}

namespace GraphicsStructures {
// FUNCTION: 0x00555820
void* __cdecl CreateWithRenderDevice(void* a, void* b)
{
    volatile int zero = 0;
    void* device = 0;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    if (mgr != 0) {
        device = mgr->GetRenderDevice();
    }
    LoadMorph(a, b, device);
    return a;
}
}
