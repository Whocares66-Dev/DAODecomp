#include <d3d9.h>
#include <map>
class D3DDriver {
public:
    struct ScratchTextureKey {
        int unk0, unk4, unk8;
        bool operator<(const ScratchTextureKey&) const;
    };
};
// FUNCTION: 0x00876050 std::map<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>::operator[]
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
