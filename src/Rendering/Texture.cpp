// The original translation unit of the object 0x0053BF50..0x0053C380 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/Texture.h"
#include "TexManager/TextureManager.h"

namespace Graphics
{
class NativeTexture
{
  public:
    virtual void Slot0();
    virtual int GetType();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual bool Lock(void *, void *, void *, void *);
    virtual bool slot17();
    virtual void vslot18();
    virtual void Unk19(int);
    struct FootprintSubobject : IMemoryFootprint
    {
        virtual void GetMemoryFootprint(int *, int *);
    };
    FootprintSubobject footprint;
};

} // namespace Graphics

class NativeTexture
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual bool slot17();
};

namespace Graphics
{
class NativeTexture;

}

// From src/Rendering/0x0053BF50_Graphics_Texture_GetType.cpp
// FUNCTION: 0x0053BF50
int Graphics::Texture::GetType()
{
    if (nativeTexture == 0)
    {
        return 0;
    }
    return nativeTexture->GetType();
}

// From src/Rendering/0x0053BF70_Graphics_Texture_BindToStage.cpp
// FUNCTION: 0x0053BF70
void Graphics::Texture::BindToStage(int stage, void *driver)
{
    if (nativeTexture != 0)
    {
        if (overrideTexture != 0)
        {
            void **vt = *(void ***)driver;
            ((void(__thiscall *)(void *, void *, int))vt[71])(driver, overrideTexture, stage);
            return;
        }
        void **vt = *(void ***)driver;
        ((void(__thiscall *)(void *, void *, int))vt[71])(driver, nativeTexture, stage);
    }
}

// From src/Rendering/0x0053BFB0_Graphics_Texture_LockMutex.cpp
// FUNCTION: 0x0053BFB0
void Graphics::Texture::LockMutex()
{
    mutex14.Lock(-1);
}

// From src/Rendering/0x0053BFD0_Graphics_Texture_GetMemoryFootprint.cpp
// FUNCTION: 0x0053BFD0
void Graphics::Texture::GetMemoryFootprint(int *first, int *second)
{
    *second = 0;
    *first = 0x6c;
    if (nativeTexture != 0)
    {
        int b, a;
        nativeTexture->footprint.GetMemoryFootprint(&a, &b);
        *first += a;
        *second += b;
    }
}

// From src/Rendering/0x0053C020_Graphics_Texture_CollectResourceFootprint.cpp
// FUNCTION: 0x0053C020
void Graphics::Texture::CollectResourceFootprint(int arg)
{
    if (nativeTexture)
    {
        nativeTexture->Unk19(arg);
    }
}

// From src/Rendering/0x0053C040_Graphics_Texture_Lock.cpp
// FUNCTION: 0x0053C040
bool Graphics::Texture::Lock(void *a, void *b, void *c, void *d)
{
    if (nativeTexture == 0)
        return false;
    return nativeTexture->Lock(a, b, c, d);
}

// FUNCTION: 0x0053BFC0
void Graphics::Texture::UnlockMutex()
{
    mutex14.Unlock();
}

// From src/Rendering/0x0053C060_Graphics_Texture_Unlock.cpp
// FUNCTION: 0x0053C060
bool Graphics::Texture::Unlock()
{
    if (nativeTexture == 0)
        return false;
    return ((NativeTexture *)nativeTexture)->slot17();
}

// From src/Rendering/0x0053C080_Graphics_Texture_ReleaseNative.cpp
// FUNCTION: 0x0053C080
void Graphics::Texture::ReleaseNative()
{
    LockMutex();
    if (ownsNative && nativeTexture)
    {
        TexManager::TextureManager *m = TexManager::TextureManager::Get();
        m->ReleaseDeviceTexture(reinterpret_cast<TextureInternal *>(nativeTexture));
    }
    nativeTexture = 0;
    UnlockMutex();
}

// From src/Rendering/0x0053C1D0_Graphics_Texture_Texture.cpp
// FUNCTION: 0x0053C1D0
Graphics::Texture::Texture() : Multithreading::SynchSafePointerList<Graphics::Texture>(), mutex14(true, 0)
{
    nativeTexture = 0;
    overrideTexture = 0;
    ownsNative = true;
}

// From src/Rendering/0x0053C290_Graphics_Texture_Texture.cpp
// FUNCTION: 0x0053C290
Graphics::Texture::~Texture()
{
    ReleaseNative();
}

// FUNCTION: 0x00423ED0
void Graphics::Texture::SetNativeTexture(TextureInternal *tex)
{
    nativeTexture = reinterpret_cast<NativeTexture *>(tex);
}

void Graphics::Texture::SetOverrideTexture(void *tex)
{
    overrideTexture = tex;
}
