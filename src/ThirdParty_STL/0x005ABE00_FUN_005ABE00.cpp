#include <hash_set>
#include <cwchar>
unsigned int __cdecl Crc32Wide(void*, int);
struct Elem12 { const wchar_t* key; int b,c; };
struct Compare {
 enum { bucket_size=4, min_buckets=8 };
 size_t operator()(const Elem12& a) const { return Crc32Wide((void*)a.key, wcslen(a.key)); }
 bool operator()(const Elem12& a,const Elem12& b) const { return wcscmp(a.key,b.key)<0; }
};
// Inserts a wide-string-keyed value into a hash table.
// FUNCTION: 0x005ABE00 stdext::_Hash<Elem12,Compare>::insert
typedef stdext::_Hash<stdext::_Hset_traits<Elem12,Compare,std::allocator<Elem12>,0> > HashType;
template HashType::_Pairib HashType::insert(const Elem12&);

