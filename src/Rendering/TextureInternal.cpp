#include "../../include/Graphics/TextureInternal.h"

int Graphics::TextureInternal::s_totalTextureBytes;

namespace Multithreading {
class Mutex {
public:
    int pad0[8];
    Mutex(bool recursive, int unused);
    bool Lock(int timeout);
~Mutex();
    bool Unlock();
};
}

namespace Graphics {
void* GetSubmitDriver();
}

#define source reinterpret_cast<Graphics::TextureSource&>(sourceStorage)
#define emb24 reinterpret_cast<Graphics::Embedded&>(sourceStorage)

// From src/Rendering/0x00554440_Graphics_TextureInternal_RegisterTextureMemory.cpp
// FUNCTION: 0x00554440
void Graphics::TextureInternal::RegisterTextureMemory() {
    int self;
    Graphics::IMemoryFootprint* fp = reinterpret_cast<Graphics::IMemoryFootprint*>(reinterpret_cast<char*>(this) + 4);
    fp->GetMemoryFootprint(&self, &registeredMemory);
    s_totalTextureBytes += registeredMemory;
}

// From src/Rendering/0x00554470_Graphics_TextureInternal_LockMutex.cpp
// FUNCTION: 0x00554470
void Graphics::TextureInternal::LockMutex() {
    if (mutex == 0) {
        mutex = new Multithreading::Mutex(true, 0);
    }
    mutex->Lock(-1);
}

// From src/Rendering/0x005544F0_Graphics_TextureInternal_UnlockMutex.cpp
// FUNCTION: 0x005544F0
void Graphics::TextureInternal::UnlockMutex() {
    mutex->Unlock();
}

// From src/Rendering/0x00554500_Graphics_TextureInternal_CopyRectFrom.cpp
// FUNCTION: 0x00554500
bool Graphics::TextureInternal::CopyRectFrom(int a0, int a1, int a2, int a3, int a4)
{
    return false;
}

// From src/Rendering/0x005545F0_Graphics_TextureInternal_TextureInternal.cpp
// FUNCTION: 0x005545F0
Graphics::TextureInternal::TextureInternal()
    : nativeTexture(0), registeredMemory(0), flag1C(false), mutex(0)
{
}

// From src/Rendering/0x00554640_Graphics_TextureInternal_TextureInternal.cpp
// FUNCTION: 0x00554640
Graphics::TextureInternal::~TextureInternal() {
    Multithreading::Mutex* m = mutex;
    if (m != 0) {
        m->~Mutex();
        operator delete(m);
    }
    mutex = 0;
    if (nativeTexture != 0) {
        void* drv = Graphics::GetSubmitDriver();
        typedef void (__thiscall *Fn)(void*, void*);
        Fn f = (Fn)(*(void***)drv)[0xd8 / 4];
        f(drv, nativeTexture);
        nativeTexture = 0;
    }
    s_totalTextureBytes -= registeredMemory;
}

// From src/Rendering/0x00874A00_Graphics_TextureInternal_BindToStage.cpp
// FUNCTION: 0x00874A00
void Graphics::TextureInternal::BindToStage(int stage) {
    stateCache->SetTexture(stage, source.GetTexture(), false);
}

// From src/Rendering/0x00874A60_Graphics_TextureInternal_BindToStageIfValid.cpp
// FUNCTION: 0x00874A60
void Graphics::TextureInternal::BindToStageIfValid(int stage) {
    if (stage >= 0) {
        void* texture = emb24.Get(0);
        stateCache->SetTexture(stage, texture);
    }
}


