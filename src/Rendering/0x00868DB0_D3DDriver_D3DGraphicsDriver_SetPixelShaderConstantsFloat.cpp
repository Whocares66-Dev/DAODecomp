namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    int* device;
    void SetPixelShaderConstantsFloat(int startRegister, int data, int count);
};
}

// FUNCTION: 0x00868DB0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, int data, int count)
{
    typedef void (__stdcall *SetPSConstF)(void* self, int startRegister, int data, int count);
    SetPSConstF fn = (SetPSConstF)(*(void***)device)[109];
    fn(device, startRegister, data, count);
}
