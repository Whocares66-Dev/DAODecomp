#pragma once
#include <stddef.h>
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/Mutex.h"
#include "ECBase/ECString.h"

class Resources;
namespace Graphics { class Texture; class TextureInternal; }

namespace TexManager {
class TexturePool;
class PendingLoads;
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
    TexturePool* GetTexturePool();                                                  // 0x00844FA0
    Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(const ECBase::ECString& name); // 0x00845600
    void AddNamedTexture(const ECBase::ECString* name, Multithreading::SynchSafePointer<Graphics::Texture>* texture); // 0x00845D00
    Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureResource(
        const ECBase::ECString& name, Resources* resource,
        Multithreading::SynchSafePointer<Graphics::Texture>* existing, int flag);   // 0x00846B90

    Multithreading::SynchSafePointer<Graphics::Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync); // 0x00845D80
    Multithreading::SynchSafePointer<void> Load(void* name, int flags, unsigned char allowAsync);                                // 0x00845D80
    Multithreading::SynchSafePointer<int> CreateRenderTarget(
        void* name, int width, int height, int mipLevels, int format,
        unsigned char flagB, unsigned char flagA, unsigned char flagC);             // 0x00847330
    Multithreading::SynchSafePointer<int> CreateRenderTarget(
        const ECBase::ECString& name, int width, int height, int mipLevels, int format,
        unsigned char flagB, unsigned char flagA, unsigned char flagC);             // 0x00847330
    Multithreading::SynchSafePointer<int> MakeTextureHandle(const void* ddsData, int size, void* existingHandle, int flag);      // 0x008456D0
    Multithreading::SynchSafePointer<Graphics::Texture> MakeTextureHandle(const void* ddsData, unsigned int size, void* existingHandle, int flag); // 0x008456D0
    void* MakeTextureHandle(void* outHandle, const void* ddsData, int size, void* existingHandle, int flag);                     // 0x008456D0
    int GetImageFormat(const ECBase::ECString* path);                                                                            // 0x008450A0
    Multithreading::SynchSafePointer<Graphics::Texture> LoadTGA(void* data, void* existing, int flags);                          // 0x00845820
    Multithreading::SynchSafePointer<Graphics::Texture> LoadWithD3DX(void* data, unsigned int size, void* existing, int flags);  // 0x00845910
    Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureFile(ECBase::ECString* path, int flags);                      // 0x00846990

    static TextureManager* s_instance;                                              // 0x00C39CFC

    char pad_0004[0x98];
    Graphics::TextureInternal* submitResource;                                      // +0x9C
    void* texturePool;                                                              // +0xA0
    PendingLoads* pendingLoads;                                                     // +0xA4
    unsigned char field_0xa8;                                                       // +0xA8
    unsigned char flagA9;                                                           // +0xA9
    char pad_00AA[2];
    int mipSkip;                                                                    // +0xAC
    Multithreading::Mutex mutexB0;                                                  // +0xB0
};

typedef char TextureManager_size[sizeof(TextureManager) == 0xD0 ? 1 : -1];
typedef char TextureManager_off_submitResource[offsetof(TextureManager, submitResource) == 0x9C ? 1 : -1];
typedef char TextureManager_off_texturePool[offsetof(TextureManager, texturePool) == 0xA0 ? 1 : -1];
typedef char TextureManager_off_pendingLoads[offsetof(TextureManager, pendingLoads) == 0xA4 ? 1 : -1];
typedef char TextureManager_off_mutexB0[offsetof(TextureManager, mutexB0) == 0xB0 ? 1 : -1];
}
