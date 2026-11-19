namespace D3DDriver {

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;  // +0x100
    void SetShaderConstants(int startRegister, int data, int count, bool vertex, bool isFloat);
};
}

// FUNCTION: 0x00868E10
void D3DDriver::D3DGraphicsDriver::SetShaderConstants(int startRegister, int data, int count, bool vertex, bool isFloat)
{
    if (vertex) {
        if (isFloat) {
            ((int (__stdcall*)(void*, int, int, int))(*(void***)device)[0x178 / 4])(device, startRegister, data, count);
            return;
        }
        ((int (__stdcall*)(void*, int, int, int))(*(void***)device)[0x180 / 4])(device, startRegister, data, count);
        return;
    }
    if (isFloat) {
        ((int (__stdcall*)(void*, int, int, int))(*(void***)device)[0x1b4 / 4])(device, startRegister, data, count);
        return;
    }
    ((int (__stdcall*)(void*, int, int, int))(*(void***)device)[0x1bc / 4])(device, startRegister, data, count);
}
