#include <hash_map>
struct Compare : stdext::hash_compare<unsigned int> { Compare& operator=(const Compare&) { return *this; } };
typedef stdext::_Hmap_traits<unsigned int, int, Compare, std::allocator<std::pair<const unsigned int, int> >, false> Traits;
// FUNCTION: 0x0040ABF0 stdext::_Hash::_Copy
template class stdext::_Hash<Traits>;
