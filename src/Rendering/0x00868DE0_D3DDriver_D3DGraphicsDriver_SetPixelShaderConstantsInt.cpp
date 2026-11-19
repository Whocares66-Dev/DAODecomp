namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;
    void SetPixelShaderConstantsInt(int startRegister, int data, int count);
};
}

// FUNCTION: 0x00868DE0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, int data, int count)
{
    typedef long (__stdcall *SetPixelShaderConstantIFn)(void* self, unsigned int reg, const int* data, unsigned int count);
    void* dev = device;
    ((SetPixelShaderConstantIFn)(*(void***)dev)[111])(dev, startRegister, (const int*)data, count);
}
