#include <map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)
template<> inline bool std::less<D3DDriver::ScratchTextureKey>::operator()(const D3DDriver::ScratchTextureKey& a, const D3DDriver::ScratchTextureKey& b) const { return static_cast<unsigned char>(a < b) != 0; }
// FUNCTION: 0x00875690 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*> >::find
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey, IDirect3DTexture9*, std::less<D3DDriver::ScratchTextureKey>, std::allocator<std::pair<const D3DDriver::ScratchTextureKey, IDirect3DTexture9*> >, false> >;
__declspec(noinline) int D3DDriver::ScratchTextureKey::operator<(const ScratchTextureKey& o) const { return width < o.width || (width == o.width && height < o.height) || (width == o.width && height == o.height && format < o.format); }
