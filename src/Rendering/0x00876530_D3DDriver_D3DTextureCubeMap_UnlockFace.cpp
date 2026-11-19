struct IDirect3DCubeTexture9;
struct IDirect3DDevice9;

namespace D3DDriver {

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};

void* GetScratchTexture(int w, int h, unsigned format, void* device);

class D3DTextureCubeMap {
public:
    virtual void vf00();
    int pad0[14];                          // +0x04 .. +0x3B
    unsigned edgeLength;                   // +0x3C
    IDirect3DCubeTexture9* deviceTexture;  // +0x40
    unsigned usage;                        // +0x44
    unsigned format;                       // +0x48
    int bytesPerPixel;                     // +0x4C
    int pool;                              // +0x50
    void UnlockFace(int face, unsigned level);
};
}

// FUNCTION: 0x00876530
void D3DDriver::D3DTextureCubeMap::UnlockFace(int face, unsigned level)
{
    if (pool == 0) {
        int size = (int)edgeLength >> level;
        if (!((unsigned)size > 0)) {
            size = 1;
        }
        D3DGraphicsDriverManager* mgr = D3DGraphicsDriverManager::Get();
        void* drv = ((void* (__thiscall*)(void*))(*(void***)mgr)[7])(mgr);
        void* dev = ((void* (__thiscall*)(void*))(*(void***)drv)[62])(drv);
        void* scratch = GetScratchTexture(size, size, format, dev);
        ((void (__stdcall*)(void*, int))(*(void***)scratch)[20])(scratch, 0);
        void* scratchSurf;
        ((int (__stdcall*)(void*, unsigned, void**))(*(void***)scratch)[18])(scratch, 0, &scratchSurf);
        void* cubeSurf;
        ((int (__stdcall*)(void*, int, unsigned, void**))(*(void***)deviceTexture)[18])(deviceTexture, face, level, &cubeSurf);
        int srcRect[4];
        srcRect[0] = 0;
        srcRect[1] = 0;
        int destPoint[2];
        destPoint[0] = 0;
        destPoint[1] = 0;
        srcRect[2] = size;
        srcRect[3] = size;
        ((int (__stdcall*)(void*, void*, int*, void*, int*))(*(void***)dev)[30])(dev, scratchSurf, srcRect, cubeSurf, destPoint);
        ((int (__stdcall*)(void*))(*(void***)scratchSurf)[2])(scratchSurf);
        ((int (__stdcall*)(void*))(*(void***)cubeSurf)[2])(cubeSurf);
    } else {
        ((void (__stdcall*)(void*, int, unsigned))(*(void***)deviceTexture)[20])(deviceTexture, face, level);
    }
}
