extern "C" void __cdecl _invalid_parameter_noinfo();

struct ContBase {};

struct ListIter {
    ContBase* _Mycont;
    void* _Ptr;
    ListIter(void* p, ContBase* c) : _Mycont(c), _Ptr(p) {}
    bool operator==(const ListIter& r) const {
        if (_Mycont == 0 || _Mycont != r._Mycont) {
            _invalid_parameter_noinfo();
        }
        return _Ptr == r._Ptr;
    }
    bool operator!=(const ListIter& r) const { return !(*this == r); }
};

struct List : ContBase {
    int _Alval;
    void* _Myhead;
    unsigned int _Mysize;
    ListIter end() { return ListIter(_Myhead, this); }
};

namespace stdext {
template <class K, class V>
struct hash_map {
    int _Traits;
    List _List;
    ListIter lower_bound(const K& key);
    ListIter find(const K& key) { return lower_bound(key); }
    ListIter end() { return _List.end(); }
    unsigned int size() const { return _List._Mysize; }
};
}

namespace ECBase {
template <class K, class V>
struct ECHashMap : public stdext::hash_map<K, V> {
    V* Find(const K& key);
};
}

namespace SmartData {
extern int g_nullAttribute;

class NamedMemberLookup {
public:
    static void* FindMember(void* map, unsigned int id);
};
}

// FUNCTION: 0x004072F0
void* __cdecl SmartData::NamedMemberLookup::FindMember(void* map, unsigned int id)
{
    ECBase::ECHashMap<unsigned int, void*>* m = (ECBase::ECHashMap<unsigned int, void*>*)map;
    if (m->size() != 0) {
        if (m->find(id) != m->end()) {
            return *m->Find(id);
        }
    }
    return &SmartData::g_nullAttribute;
}
