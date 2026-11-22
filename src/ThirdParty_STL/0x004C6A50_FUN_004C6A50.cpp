#include <hash_map>
#include <string>
#include <utility>
unsigned int Crc32Wide(void*, int);
struct Traits : std::_Container_base {
 typedef std::wstring key_type;
 typedef std::pair<std::wstring, unsigned int> value_type;
 struct key_compare {
  enum { bucket_size = 4, min_buckets = 8 };
  size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
  bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
 };
 typedef key_compare value_compare;
 typedef std::allocator<value_type> allocator_type;
 enum { _Multi = false };
 static const key_type& _Kfn(const value_type& v) { return v.first; }
 Traits(const key_compare& c) : comp(c) {}
 key_compare comp;
};
// Inserts a wide-string keyed value into the hash table.
// FUNCTION: 0x004C6A50 stdext::_Hash<Traits>::insert
template class stdext::_Hash<Traits>;




