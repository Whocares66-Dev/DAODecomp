#include <map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)
typedef std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>::const_iterator ScratchIterator;
// FUNCTION: 0x00875520 std::_Tree::const_iterator::_Inc
void (ScratchIterator::*g_Inc)() = &ScratchIterator::_Inc;
