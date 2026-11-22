#include <hash_map>
#include <string>
unsigned int Crc32Wide(void*, int);
struct Elem20 { int a[5]; bool operator==(const Elem20& x) const { return a[0]==x.a[0]; } bool operator<(const Elem20& x) const { return a[0]<x.a[0]; } };
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, Elem20, Compare, std::allocator<std::pair<const std::wstring, Elem20> >, false> Traits;
// FUNCTION: 0x004C7080 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
