#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {  }
namespace GUI { class GUIScene { public: int pad0[0x58 / 4]; ECBase::ECString name; }; }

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
    __forceinline const_iterator begin() const { return const_iterator(this, head->left); }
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
        if (entries.count) {
            i.it = entries.begin();
            i.valid = true;
        } else {
            i.valid = false;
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

namespace GUI {
class GUISystem { public:
    int pad0[0x58 / 4];
    Core::Map<int, GUIScene*> scenes;
    int SceneIdByName(const ECBase::ECString& name);
};
}
// FUNCTION: 0x00523ED0
int GUI::GUISystem::SceneIdByName(const ECBase::ECString& name) {
    Core::Map<int, GUIScene*>::Iterator i;
    for (scenes.Begin(i); i.valid; scenes.Next(i)) {
        GUIScene* scene = scenes.Value(i);
        if (scene && scene->name == name)
            return scenes.Key(i);
    }
    return -1;
}
