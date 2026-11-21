// Candidate for 0x0084D120 FacialAnimation::FacialAnimationManager::EraseBlueprint.

void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int unk0[7];
};
template<class K, class V> struct pair {
    K first;
    V second;
};
struct _Iterator_base {
    const void* _Mycont;
};
template<class T> class list {
public:
    struct _Node {
        _Node* _Next;
        _Node* _Prev;
        T _Myval;
    };
    class const_iterator : public _Iterator_base {
    public:
        _Node* _Ptr;
        __forceinline const_iterator() : _Ptr(0) {}
        __forceinline const_iterator(_Node* node, const list* owner) : _Ptr(node) {
            if (!(owner != 0)) _invalid_parameter_noinfo();
            _Mycont = owner;
        }
        __forceinline const T& operator*() const {
            if (!(_Mycont != 0)) _invalid_parameter_noinfo();
            if (!(_Ptr != ((list*)_Mycont)->_Myhead)) _invalid_parameter_noinfo();
            return _Ptr->_Myval;
        }
        __forceinline const T* operator->() const {
            return &(**this);
        }
        __forceinline bool operator==(const const_iterator& other) const {
            if (!(_Mycont != 0 && _Mycont == other._Mycont)) _invalid_parameter_noinfo();
            return _Ptr == other._Ptr;
        }
        __forceinline bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }
    };
    typedef const_iterator iterator;
    __forceinline iterator end() { return iterator(_Myhead, this); }
    __forceinline bool empty() const { return _Mysize == 0; }
    int unk0;
    _Node* _Myhead;
    unsigned _Mysize;
};
}

namespace stdext {
template<class T> class _Hash {
public:
    typedef std::list<T> List;
    typedef typename List::iterator iterator;
    int unk0;
    List _List;
    iterator erase(iterator where);
    __forceinline iterator end() { return _List.end(); }
    __forceinline bool empty() const { return _List.empty(); }
};

template<class K, class V> class hash_map : public _Hash<std::pair<const K, V> > {
public:
    typedef typename _Hash<std::pair<const K, V> >::iterator iterator;
    iterator lower_bound(const K& key);
    __forceinline iterator find(const K& key) { return lower_bound(key); }
};
}

namespace FacialAnimation {
class FacialAnimationBlueprint {
public:
    virtual ~FacialAnimationBlueprint();
};

typedef stdext::hash_map<std::wstring, FacialAnimationBlueprint*> BlueprintMap;

class FacialAnimationManager {
public:
    void EraseBlueprint(const std::wstring& name);
    BlueprintMap blueprints;
};
}

// FUNCTION: 0x0084D120
void FacialAnimation::FacialAnimationManager::EraseBlueprint(const std::wstring& name)
{
    if (!blueprints.empty()) {
        BlueprintMap::iterator it;
        it = blueprints.find(name);
        if (it != blueprints.end()) {
            FacialAnimationBlueprint* bp = it->second;
            blueprints.erase(it);
            delete bp;
        }
    }
}
