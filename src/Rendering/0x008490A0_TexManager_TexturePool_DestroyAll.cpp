#include <Multithreading/ScopedLock.h>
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
namespace std {
template<class T> struct less;
template<class T> class allocator;
template<class K, class V> struct pair;
template<class K, class V, class Compare, class Allocator, bool Multi>
struct _Tmap_traits {
    typedef K key_type;
    typedef V mapped_type;
};

template<class Traits> class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        typename Traits::key_type key;
        typename Traits::mapped_type second;
        unsigned char color,isNil;
    };
    class const_iterator {
    public:
        __forceinline const_iterator() : owner(0), ptr(0) {}
        __forceinline const_iterator(const _Tree* c, _Node* p) : owner(c), ptr(p) {}
        __declspec(noalias) void _Inc();
        __forceinline _Node* operator->() const {
            const _Tree* c = owner;
            _Node* p = ptr;
            if (!c) _invalid_parameter_noinfo();
            if (p == c->head) _invalid_parameter_noinfo();
            return p;
        }
        __forceinline bool operator==(const const_iterator& other) const {
            const _Tree* c = owner;
            _Node* end = other.ptr;
            if (!c) _invalid_parameter_noinfo();
            else if (c != other.owner) _invalid_parameter_noinfo();
            return ptr == end;
        }
        const _Tree* owner;
        _Node* ptr;
    };
    __forceinline _Node*& _Lmost() const { return head->left; }
    __forceinline const_iterator begin() const { return const_iterator(this, _Lmost()); }
    __forceinline const_iterator end() const { return const_iterator(this, head); }
    int unk0;
    _Node* head;
    unsigned count;
    void _Erase(_Node*);
};

template<class K, class V>
class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > {};
}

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
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->key : defaultKey;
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
    for (map->Begin(it, map->entries.count); it.valid; shapes.Next(it)) {
        std::vector<PoolEntry>& vec = shapes.Value(it);
        for (unsigned i=0; i<vec.Size(); ++i) {
            vec[i].texture->freeFlag = 0;
            SubtractTextureSize(vec[i].texture);
            Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
            driver->DestroyTexture(vec[i].texture);
            vec[i].texture = 0;
        }
    }
    map->entries._Erase(map->entries.head->parent);
    map->entries.head->parent = map->entries.head;
    map->entries.count = 0;
    map->entries.head->left = map->entries.head;
    map->entries.head->right = map->entries.head;
    freeCount=0;
}
