#include <map>
#include <vector>
template<> void std::vector<void*>::_Tidy();
namespace TexManager {
struct TextureShape { int d[5]; bool operator<(const TextureShape& o) const { return d[0] < o.d[0]; } };
struct PoolEntry { void* texture; bool available; };
}
// Erases a node from a texture pool map.
// FUNCTION: 0x008489C0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<void*>>>::erase
template class std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<void*>,std::less<TexManager::TextureShape>,std::allocator<std::pair<const TexManager::TextureShape,std::vector<void*> > >,false> >;


