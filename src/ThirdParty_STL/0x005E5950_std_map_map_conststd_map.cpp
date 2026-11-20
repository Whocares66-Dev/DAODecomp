#include <map>
#include <vector>
struct TexManager { struct TextureShape { int data[5]; bool operator<(const TextureShape&) const; }; struct PoolEntry { int data; }; };
// FUNCTION: 0x005E5950 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry>>>::_Tree
template class std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry>,std::less<TexManager::TextureShape>,std::allocator<std::pair<const TexManager::TextureShape,std::vector<TexManager::PoolEntry> > >,false> >;
