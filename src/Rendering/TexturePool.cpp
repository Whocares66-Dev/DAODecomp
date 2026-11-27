#include "TexManager/TexturePool.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture2D.h"
#include "Multithreading/ScopedLock.h"

typedef ECBase::ECDynArray<TexManager::PoolEntry> PoolEntries;
typedef Map<TexManager::TextureShape, PoolEntries> ShapeTable;
typedef std::_Tree<std::_Tmap_traits<TexManager::TextureShape, PoolEntries,
    std::less<TexManager::TextureShape>, std::allocator<std::pair<const TexManager::TextureShape, PoolEntries> >,
    false> > ShapeTree;

template<> ShapeTree::iterator ShapeTree::erase(iterator first, iterator last);
template<> __declspec(nothrow) void std::vector<TexManager::TexturePool::Spec>::_Tidy();
template<> __declspec(nothrow) void std::vector<TexManager::PoolEntry>::_Tidy();
template<> std::vector<TexManager::TexturePool::Spec>::size_type std::vector<TexManager::TexturePool::Spec>::size() const;
template<> void std::vector<TexManager::PoolEntry>::push_back(const TexManager::PoolEntry& value);

// FUNCTION: 0x00847830
Graphics::TextureInternal* TexManager::TexturePool::CreatePooledDeviceTexture(
    const TextureShape* shape, Graphics::GraphicsDriver* renderer)
{
    Graphics::Texture2D* texture = renderer->CreateTexture2D(shape->a, shape->b, shape->c, 0, shape->d, shape->e);
    if (texture == 0) {
        return 0;
    }
    texture->flag1C = true;
    return texture;
}

// FUNCTION: 0x008481F0
void TexManager::TexturePool::DestroyFreeTextures(int limit)
{
    if (freeCount <= 0) {
        return;
    }

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    int destroyed = 0;
    ShapeTable::Iterator cursor((ShapeTable::Iterator::UninitTag()));
    shapes.Begin(cursor);
    while (cursor.valid) {
        PoolEntries& entries = const_cast<PoolEntries&>(shapes.Value(cursor));
        for (unsigned index = 0; index < entries.size(); ++index) {
            if (entries[index].inUse == true) {
                SubtractTextureSize(entries[index].texture);
                entries[index].texture->flag1C = false;
                Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
                driver->DestroyTexture(entries[index].texture);
                entries[index].texture = 0;
                entries.VectorEraseAt(index);
                --freeCount;
                ++destroyed;
                --index;
                if (destroyed >= limit) {
                    return;
                }
            }
        }
        shapes.Next(cursor);
    }
}

// FUNCTION: 0x00849780
TexManager::TexturePool::~TexturePool()
{
    DestroyAll();
}

// FUNCTION: 0x00849820
void TexManager::TexturePool::PreallocateTextures()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Graphics::GraphicsDriver* renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unsigned i = 0;
    if (specs.size() > 0) {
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
                    std::vector<PoolEntry>& entries = shapes.entries[*spec];
                    entries.push_back(entry);
                    ++freeCount;
                    ++k;
                } while (k < spec->count);
            }
            ++i;
        } while (i < specs.size());
    }
}
