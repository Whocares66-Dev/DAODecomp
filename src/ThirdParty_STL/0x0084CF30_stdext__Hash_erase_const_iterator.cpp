#include <string>
#include <hash_set>
template<> std::wstring::~basic_string();
unsigned int __cdecl Crc32Wide(void*, int);
struct HashCompare {
    enum { bucket_size = 4, min_buckets = 8 };
    size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
    bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hset_traits<std::wstring, HashCompare, std::allocator<std::wstring>, false> Traits;
typedef stdext::_Hash<Traits> Hash;
// FUNCTION: 0x0084CF30 stdext::_Hash::erase
template Hash::iterator Hash::erase(Hash::iterator);

