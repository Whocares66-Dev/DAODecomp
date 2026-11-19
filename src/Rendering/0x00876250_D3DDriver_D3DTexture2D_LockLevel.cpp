#include <windows.h>

namespace D3DDriver {

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};

void* GetScratchTexture(int width, int height, unsigned format, unsigned pool);

class D3DTexture2D {
public:
    int pad0[5];
    int pad1[12];
    int width;
    int height;
    void* deviceTexture;
    int pad2;
    unsigned format;
    int pad3;
    int poolOrKind;
    void LockLevel(int level, void* rect, void* out, unsigned mask);
};
}

// FUNCTION: 0x00876250
void D3DDriver::D3DTexture2D::LockLevel(int level, void* rect, void* out, unsigned mask)
{
    if (poolOrKind == 0) {
        int w = width >> level;
        int h = height >> level;
        if (!((unsigned)w > 0u)) {
            w = 1;
        }
        if (!((unsigned)h > 0u)) {
            h = 1;
        }
        void* m = D3DGraphicsDriverManager::Get();
        typedef void* (__thiscall *VFn)(void*);
        void* dev = ((VFn)(*(void***)m)[7])(m);
        unsigned fmt2 = (unsigned)(size_t)((VFn)(*(void***)dev)[62])(dev);
        void* scratch = GetScratchTexture(w, h, format, fmt2);
        unsigned flags = mask & 1;
        flags += flags;
        flags |= mask & 0xc;
        flags = flags * 16;
        flags |= mask & 0x10;
        flags *= 4;
        flags |= mask & 0x20;
        flags *= 8;
        flags |= mask & 2;
        flags *= 8;
        typedef long (__stdcall *LockFn)(void*, unsigned, void*, void*, unsigned);
        ((LockFn)(*(void***)scratch)[19])(scratch, 0, out, 0, flags);
        return;
    }
    unsigned flags = mask & 1;
    flags += flags;
    flags |= mask & 0xc;
    flags = flags * 16;
    flags |= mask & 0x10;
    flags *= 4;
    flags |= mask & 0x20;
    flags *= 8;
    flags |= mask & 2;
    flags *= 8;
    typedef long (__stdcall *LockFn2)(void*, int, void*, void*, unsigned);
    ((LockFn2)(*(void***)deviceTexture)[19])(deviceTexture, level, out, rect, flags);
}
