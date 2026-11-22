#include <hash_map>
#include <string>
namespace GUI { struct AtlasEntry { int unk0; }; }
unsigned int __cdecl Crc32Wide(void*, int);
struct AtlasHash {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef stdext::hash_map<std::wstring, GUI::AtlasEntry, AtlasHash> AtlasMap;
// FUNCTION: 0x00526830 stdext::_Hash::insert
template class stdext::hash_map<std::wstring, GUI::AtlasEntry, AtlasHash>;
