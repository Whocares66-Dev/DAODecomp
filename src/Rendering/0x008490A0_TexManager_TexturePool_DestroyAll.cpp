#include <Multithreading/ScopedLock.h>
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace TexManager { class Texture { public: char pad0[0x1c]; char freeFlag; }; struct PoolEntry { Texture* texture; int unk4; }; struct TextureShape { int pad[5]; }; }
namespace std {
template<class T> class vector { public: int unk0; T* first; T* last; T* end; static T s_default; unsigned Size(); __forceinline unsigned size() const { if (!first) return 0; return last-first; }
    __forceinline T& at(unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return *(&*first+i);
    }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; } };
}
typedef std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> >::_Mybase TexturePoolTree;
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


namespace Graphics { class GraphicsDriver { public:
virtual void unk1();
virtual void unk2();
virtual void unk3();
virtual void unk4();
virtual void unk5();
virtual void unk6();
virtual void unk7();
virtual void unk8();
virtual void unk9();
virtual void unk10();
virtual void unk11();
virtual void unk12();
virtual void unk13();
virtual void unk14();
virtual void unk15();
virtual void unk16();
virtual void unk17();
virtual void unk18();
virtual void unk19();
virtual void unk20();
virtual void unk21();
virtual void unk22();
virtual void unk23();
virtual void unk24();
virtual void unk25();
virtual void unk26();
virtual void unk27();
virtual void unk28();
virtual void unk29();
virtual void unk30();
virtual void unk31();
virtual void unk32();
virtual void unk33();
virtual void unk34();
virtual void unk35();
virtual void unk36();
virtual void unk37();
virtual void unk38();
virtual void unk39();
virtual void unk40();
virtual void unk41();
virtual void unk42();
virtual void unk43();
virtual void unk44();
virtual void unk45();
virtual void unk46();
virtual void unk47();
virtual void unk48();
virtual void unk49();
virtual void DestroyTexture(TexManager::Texture*); }; GraphicsDriver* GetSubmitDriver(); }
namespace TexManager {
class TexturePool { public:
void DestroyAll(); void SubtractTextureSize(Texture*);
char pad0[0x14]; typedef Core::Map<TextureShape,std::vector<PoolEntry> > Table; Table shapes; Multithreading::Mutex mutex; int unk64; int pooledBytes; int freeCount;
}; }
// FUNCTION: 0x008490A0
void TexManager::TexturePool::DestroyAll() {
    Multithreading::ScopedLock lock(&mutex,false);
    lock.Lock(-1);
    Table* map = &shapes;
    Table::Iterator it;
    for (map->Begin(it, map->entries.size()); it.valid; shapes.Next(it)) {
        std::vector<PoolEntry>& vec = shapes.Value(it);
        for (unsigned i=0; i<vec.Size(); ++i) {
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
