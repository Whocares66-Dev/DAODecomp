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

class D3DDriver {
public:
    struct ScratchTextureKey { int width, height, format; bool operator<(const ScratchTextureKey& o) const { if (width != o.width) return width < o.width; if (height != o.height) return height < o.height; return format < o.format; } };
};

// FUNCTION: 0x00630500 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9*>>::_Erase
template class std::map<D3DDriver::ScratchTextureKey, IDirect3DTexture9*>;
