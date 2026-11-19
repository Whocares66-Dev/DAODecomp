struct IDirect3DDevice9;

namespace D3DDriver {

struct D3DVIEWPORTX {
    unsigned X, Y, Width, Height;
    float MinZ, MaxZ;
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;        // +0x100
    unsigned int clearColor;         // +0x104
    unsigned int clearStencil;       // +0x108
    int unk10C;                      // +0x10C
    float clearDepth;                // +0x110
    int pad1[(0x12c - 0x114) / 4];
    void* parameterCopy;             // +0x12C
    void Clear(unsigned int flags);
};
}

// FUNCTION: 0x008685F0
void D3DDriver::D3DGraphicsDriver::Clear(unsigned int flags)
{
    D3DVIEWPORTX vp;
    ((int (__stdcall*)(void*, void*))(*(void***)device)[0xc0 / 4])(device, &vp);
    bool restore = false;
    if (vp.X > 0) {
        D3DVIEWPORTX nvp;
        nvp.X = 0;
        nvp.Y = 0;
        nvp.Width = ((unsigned int*)parameterCopy)[4];
        nvp.Height = ((unsigned int*)parameterCopy)[5];
        nvp.MinZ = vp.MinZ;
        nvp.MaxZ = vp.MaxZ;
        ((int (__stdcall*)(void*, void*))(*(void***)device)[0xbc / 4])(device, &nvp);
        restore = true;
    }
    ((int (__stdcall*)(void*, unsigned, unsigned, unsigned, unsigned, float, unsigned))(*(void***)device)[0xac / 4])(
        device, 0, 0, flags & 7, clearColor, clearDepth, clearStencil);
    if (restore) {
        ((int (__stdcall*)(void*, void*))(*(void***)device)[0xbc / 4])(device, &vp);
    }
}
