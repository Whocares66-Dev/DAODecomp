#pragma once
// Drafted by tools/gen_headers.py for TexManager::TexturePool: verify and fix; every line is from what matched files prove.
#include "Multithreading/Mutex.h"
#include <string>
#include <stddef.h>
namespace TexManager { class Texture; }

namespace TexManager {
class TexturePool {
public:
    void AddTextureSize(TexManager::Texture* texture);  // 0x008477B0
    void DestroyAll();  // 0x008490A0
    void* find_pair(void* out, const std::wstring& key);  // 0x00847BE0
    bool Initialize(int arg);  // 0x00849960
    void ReleaseTexture(void* ptr);  // 0x00848410
    void SubtractTextureSize(TexManager::Texture* texture);  // 0x008477F0
    TexturePool();  // 0x00849B90
    ~TexturePool();  // 0x00849780
    void RecreateTextures();  // 0x00847C80
    void PreallocateTextures();  // 0x00849820
    void * AcquireTexture(int width, int height, int mips, int format, int flags);  // 0x00849980

    char pad_0000[0x44];  // +0x0 nothing proves a field here
    Multithreading::Mutex mutex;  // +0x44 structs.csv
    char pad_0064[0x4];  // +0x64 nothing proves a field here
    int pooledBytes;  // +0x68 structs.csv
    int freeCount;  // +0x6C structs.csv
};
}
typedef char TexManager__TexturePool_size[sizeof(TexManager::TexturePool) == 0x70 ? 1 : -1];
typedef char TexManager__TexturePool_off_mutex[offsetof(TexManager::TexturePool, mutex) == 0x44 ? 1 : -1];
typedef char TexManager__TexturePool_off_pooledBytes[offsetof(TexManager::TexturePool, pooledBytes) == 0x68 ? 1 : -1];
typedef char TexManager__TexturePool_off_freeCount[offsetof(TexManager::TexturePool, freeCount) == 0x6C ? 1 : -1];
