#include "TexManager/TexturePool.h"
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/TextureInternal.h"

namespace TexManager {
extern bool g_texturePoolEnabled;
}

template <>
std::vector<TexManager::PoolEntry>::size_type std::vector<TexManager::PoolEntry>::size() const;
typedef Map<TexManager::TextureShape, ECBase::ECDynArray<TexManager::PoolEntry> > ShapeMap;
template<> ShapeMap::Iterator ShapeMap::TryFind(const TexManager::TextureShape&);
template<> ECBase::ECDynArray<TexManager::PoolEntry>& ShapeMap::Tree::operator[](const TexManager::TextureShape&);
template <>
void std::vector<TexManager::PoolEntry>::push_back(const TexManager::PoolEntry& value);

// FUNCTION: 0x00849980
void* TexManager::TexturePool::AcquireTexture(int width, int height, int mips, int format, int flags)
{
    TextureShape shape;
    shape.a = width;
    shape.b = height;
    shape.c = mips;
    shape.d = format;
    shape.e = flags;

    Graphics::GraphicsDriver* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);

    if (!g_texturePoolEnabled) {
        return CreatePooledDeviceTexture(&shape, renderer);
    }

    ShapeMap::Iterator r((ShapeMap::Iterator::UninitTag()));
    r = shapes.TryFind(shape);
    if (r.valid) {
        ECBase::ECDynArray<PoolEntry>& entries = r.it->second;
        for (unsigned int i = 0; i < entries.size(); ++i) {
            if (entries[i].inUse) {
                entries[i].inUse = false;
                --freeCount;
                return entries[i].texture;
            }
        }
    }

    if (unk10 == 0) {
        Graphics::TextureInternal* tex = CreatePooledDeviceTexture(&shape, renderer);
        PoolEntry entry;
        entry.texture = tex;
        if (tex != 0) {
            entry.inUse = false;
            AddTextureSize(tex);
            std::vector<PoolEntry>& vec = shapes.entries[shape];
            vec.push_back(entry);
            return tex;
        }
    }
    return 0;
}
