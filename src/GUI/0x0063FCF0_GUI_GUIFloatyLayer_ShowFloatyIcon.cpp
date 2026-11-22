extern "C" void __cdecl _invalid_parameter_noinfo();

class CCObject;
class Floaty {
public:
    virtual ~Floaty();
    virtual void Init(bool announce, CCObject* owner, unsigned id);
    virtual bool IsKind(int kind) = 0;
    virtual bool HasStyle(int style);
    virtual void vf10();
    virtual void vf14();
    virtual void ShowIcon(void* icon);
    virtual void SignalDamage(CCObject* owner);
    int pad4[3];
    CCObject* owner;
};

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
    const_iterator* find(void* out, const K* key) const;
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
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->key : defaultKey;
    }
    __forceinline V const& Find(const K& key) const {
        struct { const void* owner; void* ptr; } out;
        typename std::map<K,V>::const_iterator* r = entries.find(&out, &key);
        const std::map<K,V>* c = (const std::map<K,V>*)r->owner;
        typename std::map<K,V>::_Node* n = r->ptr;
        typename std::map<K,V>::_Node* head = entries.head;
        if (c == 0 || c != &entries) _invalid_parameter_noinfo();
        V const* vp;
        if (n != head) {
            if (c == 0) _invalid_parameter_noinfo();
            if (n == c->head) _invalid_parameter_noinfo();
            vp = &n->second;
        } else vp = &defaultValue;
        return *vp;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}

namespace GUI {
class GUIFloatyLayer {
public:
    Core::Map<unsigned, Floaty*> tree;
    void ShowFloatyIcon(CCObject* owner, void* icon);
    void RemoveFloaty(unsigned* id);
    unsigned AddFloaty(CCObject* owner, int kind);
};
}

// FUNCTION: 0x0063FCF0
void GUI::GUIFloatyLayer::ShowFloatyIcon(CCObject* owner, void* icon)
{
    Core::Map<unsigned, Floaty*>::Iterator i;
    for (tree.Begin(i); i.valid; tree.Next(i)) {
        if (tree.Value(i)->owner == owner && tree.Value(i)->IsKind(3)) {
            unsigned id = tree.Key(i);
            if (id > 0) RemoveFloaty((unsigned*)id);
            break;
        }
    }
    if (((int*)icon)[5]) {
        owner = (CCObject*)AddFloaty(owner, 3);
        Floaty* f = tree.Find(*(unsigned*)&owner);
        if (f) f->ShowIcon(icon);
    }
}

