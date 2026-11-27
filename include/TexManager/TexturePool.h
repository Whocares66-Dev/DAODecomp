#pragma once
#include "Multithreading/Mutex.h"
#include "ECBase/ECDynArray.h"
#include "TexManager/TextureShape.h"
#include <map>
#include <vector>
#include <string>
#include <stddef.h>

namespace Graphics { class GraphicsDriver; }
namespace TexManager {
class Texture;
struct PoolEntry {
    union {
        __int64 raw;
        struct { Texture* texture; bool inUse; };
    };
};

class TexturePool {
public:
    struct Spec : TextureShape {
        unsigned int count;
    };

    void AddTextureSize(TexManager::Texture* texture);  // 0x008477B0
    void DestroyAll();  // 0x008490A0
    void DestroyFreeTextures(int maxCount);  // 0x008481F0
    void* FindShapeList(void* out, const std::wstring& key);  // 0x00847BE0
    bool Initialize(int arg);  // 0x00849960
    void ReleaseTexture(void* ptr);  // 0x00848410
    void SubtractTextureSize(TexManager::Texture* texture);  // 0x008477F0
    TexturePool();  // 0x00849B90
    ~TexturePool();  // 0x00849780
    void RecreateTextures();  // 0x00847C80
    void PreallocateTextures();  // 0x00849820
    void * AcquireTexture(int width, int height, int mips, int format, int flags);  // 0x00849980
    Texture* CreatePooledDeviceTexture(const TextureShape* shape, Graphics::GraphicsDriver* renderer);  // 0x00847830

    ECBase::ECDynArray<Spec> specs;  // +0x00
    int unk10;  // +0x10
    std::map<TextureShape, ECBase::ECDynArray<PoolEntry> > shapes;  // +0x14
    TextureShape defaultShape;  // +0x20
    ECBase::ECDynArray<PoolEntry> defaultEntries;  // +0x34
    Multithreading::Mutex mutex;  // +0x44 structs.csv
    int unk64;  // +0x64
    int pooledBytes;  // +0x68 structs.csv
    int freeCount;  // +0x6C structs.csv
};
}
typedef char TexManager__TexturePool_size[sizeof(TexManager::TexturePool) == 0x70 ? 1 : -1];
typedef char TexManager__TexturePool_off_shapes[offsetof(TexManager::TexturePool, shapes) == 0x14 ? 1 : -1];
typedef char TexManager__TexturePool_off_mutex[offsetof(TexManager::TexturePool, mutex) == 0x44 ? 1 : -1];
typedef char TexManager__TexturePool_off_pooledBytes[offsetof(TexManager::TexturePool, pooledBytes) == 0x68 ? 1 : -1];
typedef char TexManager__TexturePool_off_freeCount[offsetof(TexManager::TexturePool, freeCount) == 0x6C ? 1 : -1];
