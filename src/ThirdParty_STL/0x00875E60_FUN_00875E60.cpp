#include <map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"
__declspec(noinline) int D3DDriver::ScratchTextureKey::operator<(const ScratchTextureKey& o) const { return width < o.width || (width == o.width && height < o.height) || (width == o.width && height == o.height && format < o.format); }
namespace std { template<> struct less<D3DDriver::ScratchTextureKey> { bool operator()(const D3DDriver::ScratchTextureKey& a, const D3DDriver::ScratchTextureKey& b) const { return (unsigned char)(a < b) != 0; } }; }
// Inserts a scratch texture entry using a position hint.
// FUNCTION: 0x00875E60 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::insert
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey, IDirect3DTexture9*, std::less<D3DDriver::ScratchTextureKey>, std::allocator<std::pair<const D3DDriver::ScratchTextureKey, IDirect3DTexture9*> >, false> >;


