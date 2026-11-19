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

namespace D3DDriver { struct ScratchTextureKey { int d[3];   bool operator==(const ScratchTextureKey& o) const { return d[0] == o.d[0]; } bool operator<(const ScratchTextureKey& o) const { return d[0] < o.d[0]; } };  }
struct IDirect3DTexture9;
// FUNCTION: 0x00875640 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::_Buynode
template class std::map<D3DDriver::ScratchTextureKey,IDirect3DTexture9* >; template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*,std::less<D3DDriver::ScratchTextureKey >,std::allocator<std::pair<const D3DDriver::ScratchTextureKey,IDirect3DTexture9* > >,false > >;
