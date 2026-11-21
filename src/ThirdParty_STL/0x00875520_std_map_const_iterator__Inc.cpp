#include <map>
#include <d3d9.h>
class D3DDriver { public: struct ScratchTextureKey { int data[3]; bool operator<(const ScratchTextureKey& o) const { return data[0] < o.data[0]; } }; };
typedef std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>::const_iterator ScratchIterator;
// FUNCTION: 0x00875520 std::_Tree::const_iterator::_Inc
void (ScratchIterator::*g_Inc)() = &ScratchIterator::_Inc;
