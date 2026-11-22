#include <map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {  }
// FUNCTION: 0x00632CA0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::erase
template class std::map<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>;
template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<const D3DDriver::ScratchTextureKey,IDirect3DTexture9*> >,false> >;
