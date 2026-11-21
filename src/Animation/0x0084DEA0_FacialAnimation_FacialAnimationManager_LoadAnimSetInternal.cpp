namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* heap;
        wchar_t local[8];
    } storage;
    unsigned length;
    unsigned capacity;
    wstring();
    ~wstring();
    wstring operator+(const wstring& rhs) const;
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool FUN_004C0F10(const ECString& suffix, unsigned count) const;
    ECString Left(int count);
};
}

class String {
public:
    void ToLowerAscii(std::wstring* out);
};

void __cdecl _invalid_parameter_noinfo();

// The VC8 list iterator carries its owning container as well as its node.
namespace std {
struct _Container_base {};
struct _Iterator_base {
    const _Container_base* _Mycont;
    _Iterator_base() : _Mycont(0) {}
};
template<class T, class D, class P, class R>
struct _Bidit : _Iterator_base {};
template<class K, class V>
struct pair { K first; V second; };

template<class T>
class list : public _Container_base {
public:
    struct _Node { _Node* _Next; _Node* _Prev; T _Myval; };

    template<bool Secure>
    class _Const_iterator : public _Bidit<T, int, const T*, const T&> {
    public:
        _Node* _Ptr;
        _Const_iterator() : _Ptr(0) {}
        _Const_iterator(_Node* node, const list* owner) : _Ptr(node) {
            this->_Mycont = owner;
        }
        bool operator==(const _Const_iterator& other) const {
            if (!(this->_Mycont != 0 && this->_Mycont == other._Mycont))
                _invalid_parameter_noinfo();
            return _Ptr == other._Ptr;
        }
        bool operator!=(const _Const_iterator& other) const {
            return !(*this == other);
        }
    };

    template<bool Secure>
    class _Iterator : public _Const_iterator<Secure> {
    public:
        _Iterator() {}
        _Iterator(_Node* node, const list* owner)
            : _Const_iterator<Secure>(node, owner) {}
    };

    typedef _Iterator<true> iterator;
    int unk0;
    _Node* _Myhead;
    unsigned _Mysize;

    iterator end() { return iterator(_Myhead, this); }
    bool empty() const { return _Mysize == 0; }
};
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    typedef std::list<std::pair<const K, V> > _Mylist;
    typedef typename _Mylist::iterator iterator;
    int unk0;
    _Mylist _List;
    int pad10[18];

    iterator lower_bound(const K& key);
    __forceinline iterator find(const K& key) { return lower_bound(key); }
    iterator end() { return _List.end(); }
    bool empty() const { return _List.empty(); }
};
}

extern int DAT_00AF046C;
class Resources {
public:
    void* resource;
    void Release();
    ~Resources() { Release(); }
    static Resources Find(void* name, unsigned mode);
};
namespace OC3Ent { namespace Face { class FxAnimSet; } }

namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint();
    virtual bool Initialize();
    virtual bool Shutdown();
    virtual void* GetBlueprint(void* name, bool create);
    virtual bool UnloadBlueprintsOf(void* blueprint);
    virtual bool UnloadBlueprint(void* name);
    virtual bool LoadAnimSetFromHandle(ECBase::ECString* name, Resources* resource);

    unsigned char flag4;
    unsigned char flag5;
    char pad6[2];
    stdext::hash_map<std::wstring, OC3Ent::Face::FxAnimSet*> unk8;
    char pad60[0xa8 - 0x60];
    int mutexA8;

    static ECBase::ECString s_fxeExtension;
    bool LoadAnimSetFromResource(void* name, Resources* resource);
    bool LoadAnimSetInternal(ECBase::ECString* name);
};
}

// FUNCTION: 0x0084DEA0
bool FacialAnimation::FacialAnimationManager::LoadAnimSetInternal(ECBase::ECString* name)
{
    std::wstring lower;
    if (name->FUN_004C0F10(s_fxeExtension, s_fxeExtension.length)) {
        int length = name->length - s_fxeExtension.length;
        ((String*)&name->Left(length))->ToLowerAscii(&lower);
    } else {
        ((String*)name)->ToLowerAscii(&lower);
    }
    stdext::hash_map<std::wstring, OC3Ent::Face::FxAnimSet*>* map = &unk8;
    if (map->_List._Mysize != 0) {
        if (map->find(lower) != map->end())
            return true;
    }
    std::wstring full = lower + s_fxeExtension;
    Resources res = Resources::Find(&full, DAT_00AF046C);
    if (!res.resource) return false;
    return LoadAnimSetFromResource(&lower, &res);
}

