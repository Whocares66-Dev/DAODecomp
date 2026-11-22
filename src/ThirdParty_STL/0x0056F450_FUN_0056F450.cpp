#include <stdlib.h>
#define ldiv_t div_t
#define ldiv(a,b) div((int)(a),(int)(b))
#include <hash_map>
#include <string>
#undef ldiv
namespace Multithreading { template<class T> struct SynchSafePointer { int data[2]; bool operator==(const SynchSafePointer&) const; bool operator<(const SynchSafePointer&) const; }; }
template<class T> struct StringMap { int data[18]; bool operator==(const StringMap&) const; bool operator<(const StringMap&) const; };
unsigned int Crc32Wide(void*, int);
struct WideHash {
 enum { bucket_size = 4, min_buckets = 8 };
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.data(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
typedef std::pair<Multithreading::SynchSafePointer<void>, StringMap<void> > Mapped;
// Inserts a wide string key and value into the hash map.
// FUNCTION: 0x0056F450 stdext::_Hash::insert
template class stdext::hash_map<std::wstring, Mapped, WideHash>;
