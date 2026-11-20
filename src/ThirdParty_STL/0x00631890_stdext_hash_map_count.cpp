// Candidate for 0x00631890 stdext::hash_map<unsigned int,FollowerInfo>::count. Check: python tools/daocheck.py <this file>

void __cdecl _invalid_parameter_noinfo();

namespace stdext {
template<class K, class V> struct hash_map {
    struct iterator {
        void* _Mycont;
        void* _Ptr;
        iterator() {}
        iterator(void* ptr, void* cont) : _Mycont(cont), _Ptr(ptr) {}
        bool operator==(const iterator& rhs) const {
            if (_Mycont == 0 || _Mycont != rhs._Mycont)
                _invalid_parameter_noinfo();
            return _Ptr == rhs._Ptr;
        }
        bool operator!=(const iterator& rhs) const {
            return !(*this == rhs);
        }
    };
    struct List {
        int _Alval;
        void* _Myhead;
        int _Mysize;
        iterator end() { return iterator(_Myhead, this); }
    };
    int pad0;
    List _List;
    bool empty() const { return _List._Mysize == 0; }
    iterator end() { return _List.end(); }
    iterator lower_bound(K key);
    unsigned int count(K key);
};
}

struct FollowerInfo { int unk0; int unk4; };

// FUNCTION: 0x00631890 stdext::hash_map<unsigned int,FollowerInfo>::count
template<> unsigned int stdext::hash_map<unsigned int, FollowerInfo>::count(unsigned int key) {
    if (!empty()) {
        iterator endIt = end();
        iterator it = lower_bound(key);
        if (it != endIt) {
            return true;
        }
    }
    return false;
}
