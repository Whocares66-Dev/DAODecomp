namespace D3DDriver {

class D3DPixelShader {
public:
    void OnDeviceReset(int* device);
    int pad0[2];
    bool unk8;
    int pad1[1];
    void* shader;          // +0x10
    int pad2[1];
    void* device;          // +0x18
    int pad3[27];
    void* bytecodeCopy;    // +0x88
};

}

// FUNCTION: 0x00871400
void D3DDriver::D3DPixelShader::OnDeviceReset(int* device)
{
    if (unk8 && bytecodeCopy) {
        this->device = device;
        unk8 = false;
        typedef int (__stdcall *CreateFn)(void*, void*, void*);
        CreateFn fn = (CreateFn)(*(void***)device)[0x1a8 / 4];
        fn(device, bytecodeCopy, &shader);
    }
}
