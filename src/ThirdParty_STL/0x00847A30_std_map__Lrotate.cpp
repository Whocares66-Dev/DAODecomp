#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace TexManager {
struct TextureShape { int d[5]; bool operator==(const TextureShape& o) const { return d[0] == o.d[0]; } bool operator<(const TextureShape& o) const { return d[0] < o.d[0]; } };
struct PoolEntry { void* texture; bool available; };
}

// FUNCTION: 0x00847A30 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry>>>::_Lrotate
template class std::map<TexManager::TextureShape,std::vector<TexManager::PoolEntry> >; template class std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry>,std::less<TexManager::TextureShape>,std::allocator<std::pair<const TexManager::TextureShape,std::vector<TexManager::PoolEntry> > >,false > >;
