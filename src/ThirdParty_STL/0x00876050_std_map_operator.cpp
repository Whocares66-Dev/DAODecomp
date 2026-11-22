#include <d3d9.h>
#include <map>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)
namespace std {
template<> struct less<D3DDriver::ScratchTextureKey> {
    bool operator()(const D3DDriver::ScratchTextureKey& lhs,
                    const D3DDriver::ScratchTextureKey& rhs) const {
        return static_cast<unsigned char>(lhs < rhs) != 0;
    }
};
}
// FUNCTION: 0x00876050 std::map<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>::operator[]
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
