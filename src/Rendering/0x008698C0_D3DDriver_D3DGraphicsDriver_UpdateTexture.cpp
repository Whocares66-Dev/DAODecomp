#include "D3DDriver/D3DGraphicsDriver.h"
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

}

// FUNCTION: 0x008698C0
void D3DDriver::D3DGraphicsDriver::UpdateTexture(void* src_, void* dst_)
{
    D3DTextureObject* src = (D3DTextureObject*)src_;
    D3DTextureObject* dst = (D3DTextureObject*)dst_;
    void** vt = *(void***)device;
    ((void (__stdcall*)(void*, void*, void*))vt[0x7c / 4])(device, src->sub.GetNative(), dst->sub.GetNative());
}
