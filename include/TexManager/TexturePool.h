#pragma once
#include "Multithreading/Mutex.h"
#include "ECBase/ECDynArray.h"
#include "TexManager/TextureShape.h"
#include "Map.h"
#include <stddef.h>

namespace ECBase
{
class ECString;
}
namespace Graphics
{
class GraphicsDriver;
class TextureInternal;
} // namespace Graphics
namespace TexManager
{
struct PoolEntry
{
    union {
        __int64 raw;
        struct
        {
            Graphics::TextureInternal *texture;
            bool inUse;
        };
    };
};

class TexturePool
{
  public:
    struct Spec : TextureShape
    {
        unsigned int count;
    };

    void AddTextureSize(Graphics::TextureInternal *texture);      // 0x008477B0
    void DestroyAll();                                            // 0x008490A0
    void DestroyFreeTextures(int maxCount);                       // 0x008481F0
    bool Initialize(const ECBase::ECString &name);                // 0x00849960
    void ReleaseTexture(Graphics::TextureInternal *ptr);                               // 0x00848410
    void SubtractTextureSize(Graphics::TextureInternal *texture); // 0x008477F0
    TexturePool();                                                // 0x00849B90
    ~TexturePool();                                               // 0x00849780
    void RecreateTextures();                                      // 0x00847C80
    void PreallocateTextures();                                   // 0x00849820
    Graphics::TextureInternal *AcquireTexture(int width, int height, int mips, int format,
                         int flags); // 0x00849980
    Graphics::TextureInternal *CreatePooledDeviceTexture(const TextureShape *shape,
                                                         Graphics::GraphicsDriver *renderer); // 0x00847830

    ECBase::ECDynArray<Spec> specs;                           // +0x00
    int unk10;                                                // +0x10
    Map<TextureShape, ECBase::ECDynArray<PoolEntry> > shapes; // +0x14
    Multithreading::Mutex mutex;                              // +0x44 structs.csv
    int unk64;                                                // +0x64
    int pooledBytes;                                          // +0x68 structs.csv
    int freeCount;                                            // +0x6C structs.csv
};
} // namespace TexManager
typedef char TexManager__TexturePool_size[sizeof(TexManager::TexturePool) == 0x70 ? 1 : -1];
typedef char TexManager__TexturePool_off_shapes[offsetof(TexManager::TexturePool, shapes) == 0x14 ? 1 : -1];
typedef char TexManager__TexturePool_off_mutex[offsetof(TexManager::TexturePool, mutex) == 0x44 ? 1 : -1];
typedef char TexManager__TexturePool_off_pooledBytes[offsetof(TexManager::TexturePool, pooledBytes) == 0x68 ? 1 : -1];
typedef char TexManager__TexturePool_off_freeCount[offsetof(TexManager::TexturePool, freeCount) == 0x6C ? 1 : -1];

// Free functions defined in TexturePool.cpp, declared here once for all users.
namespace TexManager
{
void EnableTexturePool();
} // namespace TexManager
