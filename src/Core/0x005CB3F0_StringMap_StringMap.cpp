namespace std {
template<class T> struct allocator { allocator() {} };
template<class A, class B> struct pair { A first; B second; };
struct wstring { int pad[7]; wstring(); ~wstring(); };
}
namespace stdext {
template<class T> struct hash_compare { hash_compare() {} };
template<class A, class B> class _Hmap_traits {};
template<class T> class _Hash {
    int unk0[10];
public:
    __declspec(noinline) _Hash(const hash_compare<std::wstring>& pred, const std::allocator<std::pair<const std::wstring, void*> >& alloc) { unk0[0] = 0; }
    ~_Hash();
};
template<class K, class V> struct hash_map : _Hash<_Hmap_traits<K,V> > {
    hash_map() : _Hash<_Hmap_traits<K,V> >(hash_compare<K>(), std::allocator<std::pair<const K,V> >()) {}
};
}
template<class T> struct StringMap {
    stdext::hash_map<std::wstring,T> map;
    std::wstring name; T tail;
    StringMap(T pred);
};
// FUNCTION: 0x005CB3F0
template<class T> StringMap<T>::StringMap(T pred) : tail(pred) {}
template class StringMap<void*>;

