#include <hash_map>
#include <d3d9.h>
typedef stdext::_Hmap_traits<int, IDirect3DQuery9*, stdext::hash_compare<int, std::less<int> >, std::allocator<std::pair<const int, IDirect3DQuery9*> >, false> Traits;
// FUNCTION: 0x004E07B0 stdext::_Hash::erase
template class stdext::_Hash<Traits>;
