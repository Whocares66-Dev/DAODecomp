#include <hash_map>
typedef stdext::_Hmap_traits<int,int,stdext::hash_compare<int,std::less<int> >,std::allocator<std::pair<int const,int> >,0> Traits;
// Erases a range of entries from the hash map.
// FUNCTION: 0x00878E60 stdext::_Hash::erase
template class stdext::_Hash<Traits>;

