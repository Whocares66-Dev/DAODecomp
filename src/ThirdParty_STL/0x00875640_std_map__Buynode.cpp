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
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {   }
struct IDirect3DTexture9;
// FUNCTION: 0x00875640 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::_Buynode
template class std::map<D3DDriver::ScratchTextureKey,IDirect3DTexture9* >; template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*,std::less<D3DDriver::ScratchTextureKey >,std::allocator<std::pair<const D3DDriver::ScratchTextureKey,IDirect3DTexture9* > >,false > >;
