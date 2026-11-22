#include <hash_set>
#include <string>
unsigned int __cdecl Crc32Wide(void*, int);
struct StringHash {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(const std::wstring* s) const { return Crc32Wide((void*)s->c_str(), s->size()); }
    bool operator()(const std::wstring* a, const std::wstring* b) const { return *a < *b; }
};
typedef stdext::hash_multiset<const std::wstring*, StringHash> Container;
__declspec(noinline) Container::iterator test(Container* p, const std::wstring* const& key) { return p->equal_range(key).first; }
// Returns the equal range for a wide string key in the hash table.
// FUNCTION: 0x004CD100 equal_range
template class stdext::hash_multiset<const std::wstring*, StringHash>;
