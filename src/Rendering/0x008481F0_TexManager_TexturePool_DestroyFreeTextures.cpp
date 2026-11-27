#include "Map.h"
#include "TexManager/TexturePool.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/TextureInternal.h"
#include "Multithreading/ScopedLock.h"

namespace {
typedef ECBase::ECDynArray<TexManager::PoolEntry> Entries;
typedef std::map<TexManager::TextureShape, Entries> ShapeMap;
}

// FUNCTION: 0x008481F0
void TexManager::TexturePool::DestroyFreeTextures(int limit)
{
    if (freeCount <= 0)
        return;

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    int destroyed = 0;
    Map<TextureShape, Entries>::Iterator cursor((Map<TextureShape, Entries>::Iterator::UninitTag()));
    ShapeMap* table = &shapes;
    if (table->size()) {
        cursor.it = table->begin();
        cursor.valid = true;
    } else {
        cursor.valid = false;
    }
    while (cursor.valid) {
        Entries& entries = cursor.valid ? cursor.it->second : defaultEntries;
        for (unsigned index = 0; index < entries.size(); ++index) {
            if (entries[index].inUse == true) {
                SubtractTextureSize(entries[index].texture);
                reinterpret_cast<Graphics::TextureInternal*>(entries[index].texture)->flag1C = false;
                Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
                driver->DestroyTexture(entries[index].texture);
                entries[index].texture = 0;
                entries.VectorEraseAt(index);
                --freeCount;
                ++destroyed;
                --index;
                if (destroyed >= limit)
                    return;
            }
        }
        if (cursor.valid) {
            ++cursor.it;
            if (cursor.it == shapes.end())
                cursor.valid = false;
        }
    }
}
