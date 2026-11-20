#include <vector>
#include <map>
#include <utility>

namespace TexManager {
struct TextureShape { int data[5]; bool operator<(const TextureShape& other) const { return data[0] < other.data[0]; } };
struct PoolEntry { void* texture; bool available; };
}

// FUNCTION: 0x00847AD0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry>>>::_Buynode
template class std::map<TexManager::TextureShape, std::vector<TexManager::PoolEntry> >;
template class std::_Tree<std::_Tmap_traits<TexManager::TextureShape, std::vector<TexManager::PoolEntry>, std::less<TexManager::TextureShape>, std::allocator<std::pair<const TexManager::TextureShape, std::vector<TexManager::PoolEntry> > >, false> >;
