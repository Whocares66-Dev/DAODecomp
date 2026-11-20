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
    int unk0;
    List _List;
    bool empty() const { return _List._Mysize == 0; }
    iterator end() { return _List.end(); }
    iterator lower_bound(const K& key);
};
}

namespace ECBase {
template<class K, class V> struct ECHashMap : stdext::hash_map<K, V> {
    V* Find(const K& key);
};
}

struct FollowerInfo { int unk0; int unk4; };

class CCParty {
public:
    char pad0[0x2a8];
    ECBase::ECHashMap<unsigned int, FollowerInfo> followerStates;
    int ForScript_GetFollowerSubState(unsigned int id);
};

// FUNCTION: 0x006328E0
int CCParty::ForScript_GetFollowerSubState(unsigned int id)
{
    int result = 0;
    ECBase::ECHashMap<unsigned int, FollowerInfo>* m = &followerStates;
    if (!m->empty()) {
        stdext::hash_map<unsigned int, FollowerInfo>::iterator endIt = m->end();
        stdext::hash_map<unsigned int, FollowerInfo>::iterator it = m->lower_bound(id);
        if (it != endIt) {
            result = m->Find(id)->unk4;
        }
    }
    return result;
}

