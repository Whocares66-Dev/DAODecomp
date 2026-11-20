#include <map>
#include <d3d9.h>
namespace D3DDriver {
class ScratchTextureKey {
public:
 int width, height, format;
 bool operator<(const ScratchTextureKey& o) const;
};
}
// FUNCTION: 0x008754E0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*> >::_Lbound
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
