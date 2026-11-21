#include <d3d9.h>

namespace D3DDriver {

class D3DViewport {
public:
    virtual ~D3DViewport();
    virtual void Set(int x, int y, int w, int h, float minZ, float maxZ);
    virtual void vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual void vf14();
    virtual void vf18();
    virtual float GetY();
    virtual float GetMax();
};

class D3DRenderTarget {
public:
    void OnDeviceReset(IDirect3DDevice9* device);
    void CreateTexture2DTarget(IDirect3DDevice9* device);
    void CreateCubeFaceTarget(IDirect3DDevice9* device);

    // Entry receives the D3DResetable subobject, at complete-object offset +0x20.
    template<class T> T& Field(int off) { return *(T*)((char*)this + off); }
    D3DRenderTarget* Real() { return (D3DRenderTarget*)((char*)this - 0x20); }
};

}

// FUNCTION: 0x00876F30
void D3DDriver::D3DRenderTarget::OnDeviceReset(IDirect3DDevice9* device)
{
    if (Field<bool>(8)) {
        Field<bool>(8) = false;
        if (Field<bool>(0x1d)) {
            unsigned char b2 = (unsigned char)((Field<unsigned int>(-0xc) >> 2) & 1);
            if (b2 != 0) {
                IDirect3DDevice9* dev = device;
                dev->GetBackBuffer(0, Field<int>(0x28), D3DBACKBUFFER_TYPE_MONO, &Field<IDirect3DSurface9*>(0x20));
                D3DSURFACE_DESC desc;
                Field<IDirect3DSurface9*>(0x20)->GetDesc(&desc);
                Field<unsigned int>(-8) = desc.Width;
                Field<unsigned int>(-4) = desc.Height;
                D3DDriver::D3DViewport* vp = Field<D3DDriver::D3DViewport*>(-0x10);
                if (vp != 0) {
                    vp->Set(vp->vf0C(), vp->vf10(), desc.Width, desc.Height, vp->GetY(), vp->GetMax());
                }
            }
            unsigned char b1 = (unsigned char)((Field<unsigned int>(-0xc) >> 1) & 1);
            if (b1 != 0 || (Field<unsigned char>(-0xc) & 1) != 0) {
                device->GetDepthStencilSurface(&Field<IDirect3DSurface9*>(0x24));
            }
        } else {
            if (Field<unsigned char>(0x1c) != 0) {
                Real()->CreateTexture2DTarget(device);
            } else {
                Real()->CreateCubeFaceTarget(device);
            }
        }
    }
}
