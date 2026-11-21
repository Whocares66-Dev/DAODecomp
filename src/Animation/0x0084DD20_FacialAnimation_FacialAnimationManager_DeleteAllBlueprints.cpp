void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring { public: int unk0[7]; };
template<class K, class V> struct pair { K first; V second; };
template<class T> class vector {
public:
    void _Assign_n(unsigned n, const T& value);
    int unk0[4];
};
struct _Iterator_base { const void* _Mycont; };
template<class T> class list {
public:
    struct _Node { _Node* _Next; _Node* _Prev; T _Myval; };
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
        __forceinline const_iterator& operator++() {
            if (!(_Mycont != 0)) _invalid_parameter_noinfo();
            if (!(_Ptr != ((list*)_Mycont)->_Myhead)) _invalid_parameter_noinfo();
            _Ptr = _Ptr->_Next;
            return *this;
        }
        __forceinline bool operator==(const const_iterator& other) const {
            if (!(_Mycont != 0 && _Mycont == other._Mycont)) _invalid_parameter_noinfo();
            return _Ptr == other._Ptr;
        }
        __forceinline bool operator!=(const const_iterator& other) const { return !(*this == other); }
    };
    typedef const_iterator iterator;
    __forceinline iterator begin() { return iterator(_Myhead->_Next, this); }
    __forceinline iterator end() { return iterator(_Myhead, this); }
    void clear();
    int unk0;
    _Node* _Myhead;
    unsigned _Mysize;
};
}
namespace stdext {
template<class K, class V> class hash_map {
public:
    typedef std::list<std::pair<K,V> > List;
    typedef typename List::iterator iterator;
    int unk0;
    List _List;
    struct _List_position {
        iterator _Mypos;
        __forceinline _List_position(iterator it) : _Mypos(it._Ptr, (List*)it._Mycont) {}
    };
    std::vector<_List_position> _Vec;
    unsigned _Mask, _Maxidx;
    __forceinline iterator begin() { return _List.begin(); }
    __forceinline iterator end() { return _List.end(); }
    __forceinline void clear() {
        _List.clear();
        _Vec._Assign_n(9, end());
        _Mask = 1;
        _Maxidx = 1;
    }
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
    static void __fastcall DeleteAllBlueprints(BlueprintMap& blueprints);
};
}

// Shutdown passes the blueprint map at manager + 0x60 in ECX.
// FUNCTION: 0x0084DD20
void __fastcall FacialAnimation::FacialAnimationManager::DeleteAllBlueprints(BlueprintMap& blueprints) {
    BlueprintMap::iterator it;
    for (it = blueprints.begin(); it != blueprints.end(); ++it) {
        delete (*it).second;
    }
    blueprints.clear();
}

