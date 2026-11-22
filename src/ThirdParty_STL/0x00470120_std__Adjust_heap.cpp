#include <algorithm>
#include "Renderer/SOMaterialSort.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
struct MaterialSortLess {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return reinterpret_cast<const SOMaterialSort*>(this)->Less(a, b); }
};
}
// FUNCTION: 0x00470120 std::_Adjust_heap
template void std::_Adjust_heap(Graphics::IRenderableNode**, int, int, Graphics::IRenderableNode*, Renderer::MaterialSortLess);
