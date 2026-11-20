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
class TextureShape {
public:
	int a;
	int b;
	int c;
	int d;
	int e;
	bool operator<(const TextureShape& other) const;
};
struct PoolEntry { int unk0; };
}

using namespace TexManager;

// FUNCTION: 0x008479F0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry,std::allocator<TexManager::PoolEntry> >,std::less<TexManager::TextureShape>,std::allocator<std::pair<TexManager::TextureShape const ,std::vector<TexManager::PoolEntry,std::allocator<TexManager::PoolEntry> > > >,0> >::_Lbound
template class std::map<TexManager::TextureShape,std::vector<TexManager::PoolEntry> >; template class std::_Tree<std::_Tmap_traits<TexManager::TextureShape,std::vector<TexManager::PoolEntry>,std::less<TexManager::TextureShape >,std::allocator<std::pair<const TexManager::TextureShape,std::vector<TexManager::PoolEntry> > >,false > >;
