#include <Graphics/IMemoryFootprint.h>
#include <Multithreading/ScopedLock.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class Texture; }
namespace Multithreading { template<class T> class SynchSafePointer { public: T* object; int unk4; bool operator==(const SynchSafePointer&) const; }; }
namespace std { class wstring { public: int unk0[7]; }; }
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
            if (!c || c != other.owner) _invalid_parameter_noinfo();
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
    __forceinline void Begin(Iterator& i) const {
        if (entries.count == 0) {
            i.valid = false;
        } else {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    __forceinline V const& Value(const Iterator& i) const {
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


template<class T> bool Multithreading::SynchSafePointer<T>::operator==(const SynchSafePointer& other) const { return object==other.object; }
template<class Traits> void std::_Tree<Traits>::const_iterator::_Inc() {
 _Node* p=ptr;
 if(!owner) _invalid_parameter_noinfo();
 if(p->isNil) _invalid_parameter_noinfo();
 else if(!p->right->isNil) {p=p->right;while(!p->left->isNil) p=p->left;ptr=p;}
 else { _Node* parent;while(!(parent=p->parent)->isNil && p==parent->right) p=parent;ptr=parent; }
}
extern std::wstring g_emptyString;
namespace TexManager {
class TextureManager : public Graphics::IMemoryFootprint {
public:
 Core::Map<std::wstring,Multithreading::SynchSafePointer<Graphics::Texture> > map04,map34;
 int pad64[(0xb0-0x64)/4]; Multithreading::Mutex mutexB0;
 const std::wstring& FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture>& texture);
};
}
// FUNCTION: 0x008453F0
const std::wstring& TexManager::TextureManager::FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture>& texture) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 Core::Map<std::wstring,Multithreading::SynchSafePointer<Graphics::Texture> >::Iterator i;
 i.valid=false;
 if(texture.object) {
  for(map04.Begin(i);i.valid;map04.Next(i)) {
   if(map04.Value(i)==texture) return map04.Key(i);
  }
  for(map34.Begin(i);i.valid;map34.Next(i)) {
   if(map34.Value(i)==texture) return map34.Key(i);
  }
 }
 return g_emptyString;
}
