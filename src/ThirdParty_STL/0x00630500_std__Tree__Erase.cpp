#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00630500 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::_Erase
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
