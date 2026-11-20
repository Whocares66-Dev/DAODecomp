namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class K, class V> struct map {
    struct iterator { map* owner; int node; };
    int unk0;
    int head;
    iterator* find(void* out, const K* key);
    void* FindValueAddress(const K* key);
};
}
void __cdecl _invalid_parameter_noinfo();
typedef std::pair<const wchar_t*, const wchar_t*> Key;
// FUNCTION: 0x00A692A0
void* std::map<Key, void*>::FindValueAddress(const Key* key) {
    iterator local;
    iterator* n = find(&local, key);
    map* owner = n->owner;
    int idx = n->node;
    int cnt = head;
    if (owner == 0 || owner != this) _invalid_parameter_noinfo();
    if (idx != cnt) {
        if (owner == 0) _invalid_parameter_noinfo();
        if (idx == owner->head) _invalid_parameter_noinfo();
        return (char*)0 + idx + 0x14;
    }
    return (char*)this + 0x14;
}
