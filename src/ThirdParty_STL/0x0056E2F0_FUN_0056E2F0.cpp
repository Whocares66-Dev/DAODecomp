#include <hash_map>
#include <string>
#include <vector>
namespace Math { struct Vector4f { float x,y,z,w; }; }
unsigned int Crc32Wide(void*, int);
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), (int)s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::_Hmap_traits<std::wstring, std::vector<Math::Vector4f>, Compare, std::allocator<std::pair<const std::wstring, std::vector<Math::Vector4f> > >, false> Traits;
// Inserts a wide-string key and vector into the hash table.
// FUNCTION: 0x0056E2F0 stdext::_Hash::insert
template class stdext::_Hash<Traits>;
