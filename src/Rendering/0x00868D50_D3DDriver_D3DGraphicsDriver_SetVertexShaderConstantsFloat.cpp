namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    int* device;
    void SetVertexShaderConstantsFloat(int startRegister, void* data, int count);
};
}

// FUNCTION: 0x00868D50
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void* data, int count)
{
    typedef void (__stdcall *SetVSConstF)(int* self, int start, void* data, int count);
    int* vtbl = *(int**)device;
    SetVSConstF fn = (SetVSConstF)vtbl[0x178 / 4];
    fn(device, startRegister, data, count);
}
