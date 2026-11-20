struct IDirect3DCubeTexture9;

typedef void* (__thiscall *ManagerVfn)(void* self);
typedef void (__stdcall *LockFace5Fn)(void* self, unsigned, unsigned, unsigned, unsigned);
typedef void (__stdcall *LockFace6Fn)(void* self, unsigned, unsigned, unsigned, unsigned, unsigned);

namespace D3DDriver {

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};

void* GetScratchTexture(int w, int h, unsigned format, unsigned usage);

class D3DTextureCubeMap {
public:
    int pad0[15];                          // +0x00 .. +0x3B
    unsigned edgeLength;                   // +0x3C
    IDirect3DCubeTexture9* deviceTexture;  // +0x40
    unsigned usage;                        // +0x44
    unsigned format;                       // +0x48
    int bytesPerPixel;                     // +0x4C
    int pool;                              // +0x50
    void LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5);
};

}

__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0)
         | ((a & 2) ? 0x0010 : 0)
         | ((a & 4) ? 0x4000 : 0)
         | ((a & 8) ? 0x8000 : 0)
         | ((a & 0x10) ? 0x1000 : 0)
         | ((a & 0x20) ? 0x0800 : 0);
}

// FUNCTION: 0x00876350
void D3DDriver::D3DTextureCubeMap::LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    if (pool == 0) {
        unsigned size = (unsigned)((int)edgeLength >> (int)a2);
        if (!(size > 0)) {
            size = 1;
        }
        void* mgr = D3DGraphicsDriverManager::Get();
        void* drv = ((ManagerVfn)(*(void***)mgr)[7])(mgr);
        unsigned v = (unsigned)((ManagerVfn)(*(void***)drv)[62])(drv);
        void* tex = GetScratchTexture(size, size, format, v);
        unsigned f = CubeFaceFlags(a5);
        ((LockFace5Fn)(*(void***)tex)[19])(tex, 0, a4, 0, f);
        return;
    }
    unsigned f = CubeFaceFlags(a5);
    ((LockFace6Fn)(*(void***)deviceTexture)[19])(deviceTexture, a1, a2, a4, a3, f);
}
