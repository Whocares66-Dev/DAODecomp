#include "TexManager/TexturePool.h"
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

template<> std::vector<TexManager::TexturePool::Spec>::size_type std::vector<TexManager::TexturePool::Spec>::size() const;
template<> std::vector<TexManager::PoolEntry>& std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> >::operator[](const TexManager::TextureShape& key);
template<> void std::vector<TexManager::PoolEntry>::push_back(const TexManager::PoolEntry& value);

// FUNCTION: 0x00849820
void TexManager::TexturePool::PreallocateTextures()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Graphics::GraphicsDriver* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unsigned i = 0;
    if (specs.size() > 0) {
        int off = 0;
        do {
            Spec* spec;
            if (i < specs.InlineSize())
                spec = &((Spec* volatile&)specs.RawFirstRef())[i];
            else
                spec = &ECBase::ECDynArray<Spec>::s_default;
            unsigned k = 0;
            if (spec->count > 0) {
                do {
                    PoolEntry entry;
                    entry.texture = CreatePooledDeviceTexture(spec, renderer);
                    entry.inUse = true;
                    AddTextureSize(entry.texture);
                    std::vector<PoolEntry>& entries = shapes[*spec];
                    entries.push_back(entry);
                    ++freeCount;
                    ++k;
                } while (k < spec->count);
            }
            off += 24;
            ++i;
        } while (i < specs.size());
    }
}
