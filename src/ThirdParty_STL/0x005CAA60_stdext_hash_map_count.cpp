// Candidate for 0x005CAA60 stdext::hash_map<unsigned int,?>::count. Check: python tools/daocheck.py <this file>
// The game's stdext::hash_map is its own stand-in (bool count, out-of-line find), not the VC8 header's.

void __cdecl _invalid_parameter_noinfo();

namespace stdext {
template<class K, class V> class hash_map {
public:
    struct List;
    struct iterator {
        const List* _Mycont;
        void* _Ptr;
        iterator() : _Mycont(0), _Ptr(0) {}
        iterator(void* n, const List* o) : _Ptr(n) { _Mycont = o; }
        bool operator==(const iterator& right) const {
            if (_Mycont == 0 || _Mycont != right._Mycont)
                _invalid_parameter_noinfo();
            return _Ptr == right._Ptr;
        }
        bool operator!=(const iterator& right) const {
            return !(*this == right);
        }
    };
    struct List {
        int unk0;
        void* _Myhead;
        unsigned _Mysize;
        iterator end() { return iterator(_Myhead, this); }
    };
    int pad0;
    List _List;
    iterator find(const K* key);
    int count(const K* key);
};
}

// FUNCTION: 0x005CAA60 stdext::hash_map<unsigned int,?>::count
template<class K, class V>
int stdext::hash_map<K, V>::count(const K* key)
{
    if (_List._Mysize != 0) {
        void* head = _List._Myhead;
        iterator end = _List.end();
        iterator it = find(key);
        if (it != end) {
            return 1;
        }
    }
    return 0;
}

template class stdext::hash_map<unsigned int, int>;
