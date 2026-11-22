extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last - first); }
};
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
class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > {
public:
    struct FindResult { const _Tree* owner; _Node* ptr; };
    const_iterator* find(FindResult* out, const K& key) const;
};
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
    __forceinline const K& Key(const Iterator& i) const {
        return i.valid ? i.it->key : defaultKey;
    }
    __forceinline const V& FindValue(const K& key, typename std::map<K,V>::FindResult& result) const {
        const typename std::map<K, V>::const_iterator* pos = entries.find(&result, key);
        const std::map<K, V>* owner = static_cast<const std::map<K,V>*>(pos->owner);
        typename std::map<K,V>::_Node* node = pos->ptr;
        typename std::map<K,V>::_Node* head = entries.head;
        if (!owner || owner != &entries) _invalid_parameter_noinfo();
        if (node != head) {
            if (!owner) _invalid_parameter_noinfo();
            if (node == owner->head) _invalid_parameter_noinfo();
            return node->second;
        }
        return defaultValue;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}

namespace GraphicsStructures {
class Object;
class CrustHookMap {
public:
    typedef std::vector<void*> NodeList;
    typedef Core::Map<unsigned, NodeList*> Hooks;
    Hooks hooks;
    Object* followedObject;
    bool HasSameNodeCounts(const CrustHookMap& otherMap) const;
};
}

// FUNCTION: 0x00562E50
bool GraphicsStructures::CrustHookMap::HasSameNodeCounts(const CrustHookMap& otherMap) const
{
    bool same = true;
    Hooks::Iterator i;
    std::map<unsigned, NodeList*>::FindResult first, second;
    for (hooks.Begin(i); i.valid; hooks.Next(i)) {
        unsigned key = hooks.Key(i);
        NodeList* nodes = hooks.FindValue(key, first);
        NodeList* otherNodes = otherMap.hooks.FindValue(key, second);
        if (nodes && otherNodes && nodes->size() != otherNodes->size())
        {
            same = false;
            break;
        }
    }
    return same;
}
