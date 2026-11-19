namespace D3DDriver {
class D3DStateCache {
public:
    int unk0;
    void SetPixelShader(void* pixelShader, bool force);
};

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

class D3DGraphicsDriver {
public:
    int pad0[0x1ac / 4];
    D3DStateCache stateCache;
    void SetPixelShader(D3DPixelShaderObject* obj);
};
}

// FUNCTION: 0x00868CF0
void D3DDriver::D3DGraphicsDriver::SetPixelShader(D3DPixelShaderObject* obj)
{
    void* pixelShader = obj->GetNativePixelShader();
    stateCache.SetPixelShader(pixelShader, false);
}
