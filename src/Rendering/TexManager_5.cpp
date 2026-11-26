#include <Multithreading/ScopedLock.h>
#include <map>
#include <string>
#include "ECBase/ECDynArray.h"
#include "Graphics/GraphicsDriver.h"

namespace TexManager {

class TextureManager {
public:
    int pad0[0xac / 4];
    int mipSkip;
    void SetMipSkip(int mipSkip);
};

}

namespace TexManager { class Texture { public: char pad0[0x1c]; char freeFlag; }; struct PoolEntry { Texture* texture; int unk4; }; struct TextureShape { int pad[5]; }; }
typedef std::map<TexManager::TextureShape, ECBase::ECDynArray<TexManager::PoolEntry> >::_Mybase TexturePoolTree;
template<> void TexturePoolTree::_Erase(_Nodeptr);

namespace Core {
template<class K, class V> class Map {
public:
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i, unsigned count) const {
        if (count == 0) {
            i.valid = false;
        } else {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    __forceinline V& Value(const Iterator& i) {
        return i.valid ? const_cast<V&>(i.it->second) : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}


namespace Graphics {  GraphicsDriver* GetSubmitDriver(); }
namespace TexManager {
class TexturePool { public:
void DestroyAll(); void SubtractTextureSize(Texture*);
char pad0[0x14]; typedef Core::Map<TextureShape,ECBase::ECDynArray<PoolEntry> > Table; Table shapes; Multithreading::Mutex mutex; int unk64; int pooledBytes; int freeCount;
}; }

// From src/Rendering/0x00844F70_TexManager_TextureManager_SetMipSkip.cpp
// FUNCTION: 0x00844F70
void TexManager::TextureManager::SetMipSkip(int mipSkip) {
    if (this->mipSkip != mipSkip) {
        this->mipSkip = mipSkip;
    }
}

// From src/Rendering/0x008490A0_TexManager_TexturePool_DestroyAll.cpp
// FUNCTION: 0x008490A0
void TexManager::TexturePool::DestroyAll() {
    Multithreading::ScopedLock lock(&mutex,false);
    lock.Lock(-1);
    Table* map = &shapes;
    Table::Iterator it;
    for (map->Begin(it, map->entries.size()); it.valid; shapes.Next(it)) {
        ECBase::ECDynArray<PoolEntry>& vec = shapes.Value(it);
        for (unsigned i=0; i<vec.size(); ++i) {
            vec[i].texture->freeFlag = 0;
            SubtractTextureSize(vec[i].texture);
            Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
            driver->DestroyTexture(vec[i].texture);
            vec[i].texture = 0;
        }
    }
    map->entries.clear();
    freeCount=0;
}
