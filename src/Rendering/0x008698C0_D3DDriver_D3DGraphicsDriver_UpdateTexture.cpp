namespace D3DDriver {

class D3DSubTexture {
public:
    virtual void* GetNative();
};

class D3DTextureObject {
public:
    int pad0[0x2c / 4];
    D3DSubTexture sub;
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;
    void UpdateTexture(D3DTextureObject* src, D3DTextureObject* dst);
};

}

// FUNCTION: 0x008698C0
void D3DDriver::D3DGraphicsDriver::UpdateTexture(D3DTextureObject* src, D3DTextureObject* dst)
{
    void** vt = *(void***)device;
    ((void (__stdcall*)(void*, void*, void*))vt[0x7c / 4])(device, src->sub.GetNative(), dst->sub.GetNative());
}
