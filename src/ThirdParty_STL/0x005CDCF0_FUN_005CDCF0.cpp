#include <hash_map>
#include <string>
class String { public: unsigned int LowerCaseCrc32() const; };
struct StringHash {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(const std::wstring& s) const { return reinterpret_cast<const String&>(s).LowerCaseCrc32(); }
    bool operator()(const std::wstring& a, const std::wstring& b) const { return reinterpret_cast<const String&>(a).LowerCaseCrc32() < reinterpret_cast<const String&>(b).LowerCaseCrc32(); }
};
typedef stdext::_Hmap_traits<std::wstring, __int64, StringHash, std::allocator<std::pair<const std::wstring, __int64> >, false> Traits;
// Inserts a value into a hash table, splitting a bucket when needed.
// FUNCTION: 0x005CDCF0 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
