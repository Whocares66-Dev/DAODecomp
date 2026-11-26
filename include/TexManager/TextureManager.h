#pragma once
#include <stddef.h>
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"

namespace Graphics { class Texture; }

namespace TexManager {
// Singleton texture manager: sizeof 0xD0 (TextureManager::Get 0x008472C0 pushes 0xD0 before operator new).
// RTTI: Graphics::IMemoryFootprint at +0 (vftable 0x00B2B2B8, 2 slots).
class TextureManager : public Graphics::IMemoryFootprint {
public:
    virtual ~TextureManager();                                                      // slot 0, 0x00845CE0
    virtual void GetMemoryFootprint(int* total, int* video);                        // slot 1, 0x00846680

    TextureManager();                                                               // 0x008470B0
    static TextureManager* Get();                                                   // 0x008472C0
    static void DestroyInstance();                                                  // 0x00844F10
    void Shutdown();                                                                // 0x00845020
    void ReloadTextures(bool all);                                                  // 0x00846E50

    Multithreading::SynchSafePointer<Graphics::Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync); // 0x00845D80
    Multithreading::SynchSafePointer<void> Load(void* name, int flags, unsigned char allowAsync);                                // 0x00845D80
    Multithreading::SynchSafePointer<int> CreateRenderTarget(
        void* name, int width, int height, int mipLevels, int format,
        unsigned char flagB, unsigned char flagA, unsigned char flagC);             // 0x00847330
    Multithreading::SynchSafePointer<int> MakeTextureHandle(const void* ddsData, int size, void* existingHandle, int flag);      // 0x008456D0
    void* MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag);                     // 0x008456D0

    static TextureManager* s_instance;                                              // 0x00C39CFC

    char pad_0004[0x9C];
    void* texturePool;                                                              // +0xA0
    char pad_00A4[0x2C];
};

typedef char TextureManager_size[sizeof(TextureManager) == 0xD0 ? 1 : -1];
typedef char TextureManager_off_texturePool[offsetof(TextureManager, texturePool) == 0xA0 ? 1 : -1];
}
