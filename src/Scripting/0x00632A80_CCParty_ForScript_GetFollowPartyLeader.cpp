void __cdecl _invalid_parameter_noinfo();

namespace stdext {
struct ListIter {
    const void* cont;
    unsigned int ptr;
    ListIter() {}
    ListIter(unsigned int p, const void* c) : ptr(p), cont(c) {}
    bool operator==(const ListIter& r) const {
        if (cont == 0 || cont != r.cont) _invalid_parameter_noinfo();
        return ptr == r.ptr;
    }
};
struct List {
    void* firstIter;
    unsigned int head;
    int size;
    ListIter end() { return ListIter(head, this); }
};
template<class K, class V> class hash_map {
public:
    int comp;
    List list;
    ListIter* lower_bound(ListIter* out, const K* key);
    ListIter end() { return list.end(); }
};
}

namespace ECBase {
template<class K, class V> class ECHashMap {
public:
    void* Find(const K* key);
};
}

class CCParty {
public:
    int pad0[0x2a8 / 4];
    stdext::hash_map<unsigned int, int> followMap;
    unsigned char ForScript_GetFollowPartyLeader(unsigned int key);
};

// FUNCTION: 0x00632A80
unsigned char CCParty::ForScript_GetFollowPartyLeader(unsigned int key)
{
    stdext::hash_map<unsigned int, int>* m = &followMap;
    unsigned char result = 1;
    if (m->list.size != 0) {
        stdext::ListIter e = m->end();
        stdext::ListIter it;
        m->lower_bound(&it, &key);
        if (!(it == e)) {
            void* v = ((ECBase::ECHashMap<unsigned int, int>*)m)->Find(&key);
            result = *((unsigned char*)v + 9);
        }
    }
    return result;
}
