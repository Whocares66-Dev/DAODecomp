struct Iterator;
namespace std {
template<class K, class V> struct map {
    void erase(void* out, void* first, void* second);
    void FUN_005B8130(Iterator* it);
};
}
struct Iterator {
    void* first;
    void* second;
    unsigned char valid;
};
// Erases the range held by a valid iterator and clears its validity flag.
// FUNCTION: 0x005B8130
template<class K, class V> void std::map<K, V>::FUN_005B8130(Iterator* it)
{
    if (it->valid) {
        int local[2];
        erase(local, it->first, it->second);
        it->valid = 0;
    }
}
template void std::map<int, void*>::FUN_005B8130(Iterator*);

