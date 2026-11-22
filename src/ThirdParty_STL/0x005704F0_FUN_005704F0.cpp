#include <hash_map>
#include <string>
#include <vector>
namespace Math { struct Vector4f { float x,y,z,w; }; }
template<class T> class StringMap { char data[40]; public: StringMap(const StringMap&); ~StringMap(); };
unsigned int Crc32Wide(void*, int);
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef StringMap<std::vector<Math::Vector4f> > Value;
typedef stdext::hash_map<std::wstring, Value, Compare> Map;
// Inserts a string-keyed value into the hash table.
// FUNCTION: 0x005704F0 stdext::_Hash::insert
void force(Map& m, const Map::value_type& v) { m.insert(v); }
