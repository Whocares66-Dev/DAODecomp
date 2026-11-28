#pragma once
#include <stddef.h>
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/Mutex.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

class Resources;
namespace Graphics
{
class Texture;
class TextureInternal;
} // namespace Graphics

namespace TexManager
{
class TexturePool;
class PendingLoads;
// Singleton texture manager: sizeof 0xD0 (TextureManager::Get 0x008472C0 pushes
// 0xD0 before operator new). RTTI: Graphics::IMemoryFootprint at +0 (vftable
// 0x00B2B2B8, 2 slots).
class TextureManager : public Graphics::IMemoryFootprint
{
  public:
    typedef Multithreading::SynchSafePointer<Graphics::Texture> TexturePtr;
    typedef WStringMap<TexturePtr> TextureMap;

    virtual ~TextureManager();                               // 0x00845C30 (slot 0 deleting destructor:
                                                             // 0x00845CE0)
    virtual void GetMemoryFootprint(int *total, int *video); // slot 1, 0x00846680

    TextureManager();                                                                                    // 0x008470B0
    static TextureManager *Get();                                                                        // 0x008472C0
    static void DestroyInstance();                                                                       // 0x00844F10
    void Shutdown();                                                                                     // 0x00845020
    void ReloadTextures(bool all);                                                                       // 0x00846E50
    TexturePool *GetTexturePool();                                                                       // 0x00844FA0
    Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(const ECBase::ECString &name); // 0x00845600
    void ReleaseDeviceTexture(Graphics::TextureInternal *texture);                                       // 0x00844FE0
    const ECBase::ECString &FindNameByTexture(const TexturePtr &texture);                                // 0x008453F0
    void AddNamedTexture(const ECBase::ECString &name,
                         const TexturePtr &texture); // 0x00845D00
    void AddCreatedTexture(const ECBase::ECString &name,
                           const TexturePtr &texture); // 0x00845D40
    TexturePtr CreateTexture(const ECBase::ECString &name, int width, int height, int mipLevels, int usage,
                             int format);                      // 0x00846460
    void AssignDefaultTexture(TexturePtr &texture);            // 0x008465E0
    static TexturePtr GetResourceTexture(Resources *resource); // 0x00845BE0
    Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureResource(
        const ECBase::ECString &name, Resources *resource,
        Multithreading::SynchSafePointer<Graphics::Texture> *existing,
        int flag); // 0x00846B90

    Multithreading::SynchSafePointer<Graphics::Texture> Load(const ECBase::ECString &name, int flags,
                                                             unsigned char allowAsync);           // 0x00845D80
    Multithreading::SynchSafePointer<void> Load(void *name, int flags, unsigned char allowAsync); // 0x00845D80
    TexturePtr CreateRenderTarget(const ECBase::ECString *name, int width, int height, int mipLevels, int format,
                                  unsigned char clear, unsigned char flagA,
                                  unsigned char flagB); // 0x00847330
    Multithreading::SynchSafePointer<int> CreateRenderTarget(void *name, int width, int height, int mipLevels,
                                                             int format, unsigned char flagB, unsigned char flagA,
                                                             unsigned char flagC); // 0x00847330
    Multithreading::SynchSafePointer<int> CreateRenderTarget(const ECBase::ECString &name, int width, int height,
                                                             int mipLevels, int format, unsigned char flagB,
                                                             unsigned char flagA, unsigned char flagC); // 0x00847330
    Multithreading::SynchSafePointer<int> MakeTextureHandle(const void *ddsData, int size, void *existingHandle,
                                                            int flag); // 0x008456D0
    Multithreading::SynchSafePointer<Graphics::Texture> MakeTextureHandle(const void *ddsData, unsigned int size,
                                                                          void *existingHandle, int flag); // 0x008456D0
    void *MakeTextureHandle(void *outHandle, const void *ddsData, int size, void *existingHandle,
                            int flag);                          // 0x008456D0
    void SetFlag_0xA9(unsigned char flag, const wchar_t *name); // 0x00844F40
    void FlushPendingLoads();                                   // 0x00844F60
    void FUN_00845A50();                                        // 0x00845A50 (ReleaseGraphicsCaches 0x006C5200 calls it
                                                                // with no arguments)
    void SetMipSkip(int mipSkip);                               // 0x00844F70
    void SetNextTextureSize(int width, int height);             // 0x00844FB0
    int GetImageFormat(const ECBase::ECString *path);           // 0x008450A0
    TexturePtr LoadTGA(const void *data, TexturePtr *existing,
                       int flags);                                                                 // 0x00845820
    TexturePtr LoadWithD3DX(const void *data, unsigned int size, TexturePtr *existing, int flags); // 0x00845910
    Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureFile(ECBase::ECString *path,
                                                                        int flags); // 0x00846990

    static TextureManager *s_instance; // 0x00C39CFC

    TextureMap textures;                           // +0x04
    TextureMap names;                              // +0x34
    ECBase::ECDynArray<TexturePtr> textureHandles; // +0x64
    unsigned char flag74;                          // +0x74
    unsigned char flag75;                          // +0x75
    ECBase::ECString defaultTextureName;           // +0x78
    TexturePtr defaultTexture;                     // +0x94
    Graphics::TextureInternal *submitResource;     // +0x9C
    TexturePool *texturePool;                      // +0xA0
    PendingLoads *pendingLoads;                    // +0xA4
    unsigned char field_0xa8;                      // +0xA8
    unsigned char flagA9;                          // +0xA9
    char pad_00AA[2];
    int mipSkip;                   // +0xAC
    Multithreading::Mutex mutexB0; // +0xB0
};

typedef char TextureManager_size[sizeof(TextureManager) == 0xD0 ? 1 : -1];
typedef char TextureManager_off_textures[offsetof(TextureManager, textures) == 0x04 ? 1 : -1];
typedef char TextureManager_off_names[offsetof(TextureManager, names) == 0x34 ? 1 : -1];
typedef char TextureManager_off_textureHandles[offsetof(TextureManager, textureHandles) == 0x64 ? 1 : -1];
typedef char TextureManager_off_defaultTextureName[offsetof(TextureManager, defaultTextureName) == 0x78 ? 1 : -1];
typedef char TextureManager_off_defaultTexture[offsetof(TextureManager, defaultTexture) == 0x94 ? 1 : -1];
typedef char TextureManager_off_submitResource[offsetof(TextureManager, submitResource) == 0x9C ? 1 : -1];
typedef char TextureManager_off_texturePool[offsetof(TextureManager, texturePool) == 0xA0 ? 1 : -1];
typedef char TextureManager_off_pendingLoads[offsetof(TextureManager, pendingLoads) == 0xA4 ? 1 : -1];
typedef char TextureManager_off_mutexB0[offsetof(TextureManager, mutexB0) == 0xB0 ? 1 : -1];
} // namespace TexManager
