#include "D3DDriver/D3DTexture2D.h"

namespace D3DDriver {

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};

void* GetScratchTexture(int w, int h, unsigned format, IDirect3DDevice9* device);
}

// FUNCTION: 0x00876450
void D3DDriver::D3DTexture2D::UnlockLevel(int level)
{
    if (pool == 0) {
        int w = width >> level;
        int h = height >> level;
        if ((unsigned)w <= 0) {
            w = 1;
        }
        if ((unsigned)h <= 0) {
            h = 1;
        }
        D3DGraphicsDriverManager* mgr = D3DGraphicsDriverManager::Get();
        void* a = ((void* (__thiscall*)(void*))(*(void***)mgr)[7])(mgr);
        IDirect3DDevice9* dev = (IDirect3DDevice9*)((void* (__thiscall*)(void*))(*(void***)a)[62])(a);
        IDirect3DTexture9* scratch = (IDirect3DTexture9*)GetScratchTexture(w, h, format, dev);
        ((void (__stdcall*)(IDirect3DTexture9*, unsigned))(*(void***)scratch)[20])(scratch, 0);
        void* scratchSurf;
        ((void (__stdcall*)(IDirect3DTexture9*, unsigned, void**))(*(void***)scratch)[18])(scratch, 0, &scratchSurf);
        void* levelSurf;
        ((void (__stdcall*)(IDirect3DTexture9*, int, void**))(*(void***)deviceTexture)[18])(deviceTexture, level, &levelSurf);
        ((void (__stdcall*)(IDirect3DDevice9*, void*, void*, void*, void*))(*(void***)dev)[30])(dev, scratchSurf, 0, levelSurf, 0);
        ((unsigned (__stdcall*)(void*))(*(void***)scratchSurf)[2])(scratchSurf);
        ((unsigned (__stdcall*)(void*))(*(void***)levelSurf)[2])(levelSurf);
    } else {
        ((void (__stdcall*)(IDirect3DTexture9*, unsigned))(*(void***)deviceTexture)[20])(deviceTexture, level);
    }
}
