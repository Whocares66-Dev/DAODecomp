#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

class D3DPixelShaderObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void* GetNativePixelShader();
};

}

// FUNCTION: 0x00868CF0
void D3DDriver::D3DGraphicsDriver::SetPixelShader(void* obj_)
{
    D3DPixelShaderObject* obj = (D3DPixelShaderObject*)obj_;
    void* pixelShader = obj->GetNativePixelShader();
    stateCache.SetPixelShader(pixelShader, false);
}
