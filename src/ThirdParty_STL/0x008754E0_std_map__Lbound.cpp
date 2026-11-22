#include <map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)
namespace std {
 template<> struct less<D3DDriver::ScratchTextureKey> {
 bool operator()(const D3DDriver::ScratchTextureKey& a, const D3DDriver::ScratchTextureKey& b) const { return static_cast<unsigned char>(a < b) != 0; }
 };
}
// FUNCTION: 0x008754E0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*> >::_Lbound
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
