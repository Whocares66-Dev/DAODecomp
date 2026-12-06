// The original translation unit of the object 0x0053BF50..0x0053C380 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "TexManager/TextureManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class NativeTexture : public TextureInternal
{
};
} // namespace Graphics

// FUNCTION: 0x00423ED0
void Graphics::Texture::SetNativeTexture(TextureInternal *tex)
{
    nativeTexture = static_cast<NativeTexture *>(tex);
}

// From src/Rendering/0x0053BF50_Graphics_Texture_GetType.cpp
// FUNCTION: 0x0053BF50
int Graphics::Texture::GetType()
{
    if (nativeTexture == 0)
    {
        return 0;
    }
    return nativeTexture->GetKind();
}

// From src/Rendering/0x0053BF70_Graphics_Texture_BindToStage.cpp
// FUNCTION: 0x0053BF70
void Graphics::Texture::BindToStage(int stage, void *driver)
{
    if (nativeTexture != 0)
    {
        if (overrideTexture != 0)
        {
            static_cast<Graphics::GraphicsDriver *>(driver)->SetTexture(overrideTexture, stage);
            return;
        }
        static_cast<Graphics::GraphicsDriver *>(driver)->SetTexture(nativeTexture, stage);
    }
}

// From src/Rendering/0x0053BFB0_Graphics_Texture_LockMutex.cpp
// FUNCTION: 0x0053BFB0
void Graphics::Texture::LockMutex()
{
    mutex14.Lock(-1);
}

// FUNCTION: 0x0053BFC0
void Graphics::Texture::UnlockMutex()
{
    mutex14.Unlock();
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
        nativeTexture->GetMemoryFootprint(&a, &b);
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
        nativeTexture->CollectResourceFootprint(reinterpret_cast<MemoryFootprintTally *>(arg));
    }
}

// From src/Rendering/0x0053C040_Graphics_Texture_Lock.cpp
// FUNCTION: 0x0053C040
bool Graphics::Texture::Lock(void *a, void *b, void *c, void *d)
{
    if (nativeTexture == 0)
        return false;
    return nativeTexture->LockTopLevel(static_cast<int *>(a), static_cast<int *>(b), static_cast<int *>(c),
                                       static_cast<void **>(d));
}

// From src/Rendering/0x0053C060_Graphics_Texture_Unlock.cpp
// FUNCTION: 0x0053C060
bool Graphics::Texture::Unlock()
{
    if (nativeTexture == 0)
        return false;
    return nativeTexture->UnlockTopLevel();
}

// From src/Rendering/0x0053C080_Graphics_Texture_ReleaseNative.cpp
// FUNCTION: 0x0053C080
void Graphics::Texture::ReleaseNative()
{
    LockMutex();
    if (ownsNative && nativeTexture)
    {
        TexManager::TextureManager *m = TexManager::TextureManager::Get();
        m->ReleaseDeviceTexture(nativeTexture);
    }
    nativeTexture = 0;
    UnlockMutex();
}

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x0053C0C0
template <> Multithreading::SynchSafePointerList<Graphics::Texture>::SynchSafePointerList()
{
    this->strongCount = 0;
}

// FUNCTION: 0x0053C110
template <> Multithreading::SynchSafePointerList<Graphics::Texture>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<Graphics::Texture> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<Graphics::Texture> *)v->Back())->operator=(0);
        v = &self->holders;
    }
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

void Graphics::Texture::SetOverrideTexture(void *tex)
{
    overrideTexture = tex;
}
