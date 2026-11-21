#include <string>
#include <hash_map>
struct Compare : stdext::hash_compare<unsigned int> { bool operator()(unsigned a, unsigned b) const { return a < b; } Compare& operator=(const Compare&) { return *this; } };
typedef stdext::_Hmap_traits<unsigned int, std::wstring, Compare, std::allocator<std::pair<const unsigned int, std::wstring> >, false> Traits;
struct Expose : stdext::_Hash<Traits> { static void (stdext::_Hash<Traits>::*get())(const stdext::_Hash<Traits>&) { return &Expose::_Copy; } };
// FUNCTION: 0x005CD750 stdext::_Hash::_Copy
void (stdext::_Hash<Traits>::*force_copy)(const stdext::_Hash<Traits>&) = Expose::get();


