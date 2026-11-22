#include <hash_map>
#include <wchar.h>
unsigned int Crc32Wide(void*, int);
struct Compare {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const wchar_t* s) const { return Crc32Wide((void*)s, (int)wcslen(s)); }
 bool operator()(const wchar_t* a, const wchar_t* b) const { return wcscmp(a,b)<0; }
};
// FUNCTION: 0x005AB940 stdext::_Hash::lower_bound
template class stdext::hash_map<const wchar_t*, int, Compare>;
