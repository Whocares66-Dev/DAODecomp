// The original translation unit of the object 0x0053BF50..0x0053C380 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "TexManager/TextureManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

// FUNCTION: 0x00423ED0
void Graphics::Texture::SetNativeTexture(TextureInternal *tex)
{
    nativeTexture = tex;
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
void Graphics::Texture::BindToStage(int stage, Graphics::GraphicsDriver *driver)
{
    if (nativeTexture != 0)
    {
        if (overrideTexture != 0)
        {
            driver->SetTexture(overrideTexture, stage);
            return;
        }
        driver->SetTexture(nativeTexture, stage);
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
void Graphics::Texture::CollectResourceFootprint(MemoryFootprintTally *tally)
{
    if (nativeTexture)
    {
        nativeTexture->CollectResourceFootprint(tally);
    }
}

// From src/Rendering/0x0053C040_Graphics_Texture_Lock.cpp
// FUNCTION: 0x0053C040
bool Graphics::Texture::Lock(int *width, int *height, int *pitch, void **bits)
{
    if (nativeTexture == 0)
        return false;
    return nativeTexture->LockTopLevel(width, height, pitch, bits);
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

// FUNCTION: 0x0053C0C0 Multithreading::SynchSafePointerList<Graphics::Texture>::SynchSafePointerList

// FUNCTION: 0x0053C110 Multithreading::SynchSafePointerList<Graphics::Texture>::~SynchSafePointerList

// From src/Rendering/0x0053C1D0_Graphics_Texture_Texture.cpp
// FUNCTION: 0x0053C1D0
Graphics::Texture::Texture() : Multithreading::SynchSafePointerList<Graphics::Texture>(), mutex14(true, 0)
{
    nativeTexture = 0;
    overrideTexture = 0;
    ownsNative = true;
}

// FUNCTION: 0x0053C280 [thunk]:Graphics::Texture::`vector deleting destructor'

// From src/Rendering/0x0053C290_Graphics_Texture_Texture.cpp
// FUNCTION: 0x0053C290
Graphics::Texture::~Texture()
{
    ReleaseNative();
}

// FUNCTION: 0x0053C320 Multithreading::SynchSafePointerList<Graphics::Texture>::`scalar deleting destructor'
// FUNCTION: 0x0053C350 Graphics::Texture::`scalar deleting destructor'

void Graphics::Texture::SetOverrideTexture(Graphics::TextureInternal *tex)
{
    overrideTexture = tex;
}
