#include <map>
#include <d3d9.h>
namespace D3DDriver {
class ScratchTextureKey {
public:
 int width, height, format;
 bool operator<(const ScratchTextureKey& o) const;
};
}
// FUNCTION: 0x00875690 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*> >::find
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
template class std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey, IDirect3DTexture9*, std::less<D3DDriver::ScratchTextureKey>, std::allocator<std::pair<const D3DDriver::ScratchTextureKey, IDirect3DTexture9*> >, false> >;
__declspec(noinline) bool D3DDriver::ScratchTextureKey::operator<(const ScratchTextureKey& o) const { return width < o.width || (width == o.width && height < o.height) || (width == o.width && height == o.height && format < o.format); }
