#include <algorithm>
#include "Renderer/SOMaterialSort.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IRenderableNode; }
namespace Renderer {
struct MaterialSortLess {
 bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return reinterpret_cast<const SOMaterialSort*>(this)->Less(a,b); }
};
}
// FUNCTION: 0x004706A0 std::_Unguarded_partition<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template std::pair<Graphics::IRenderableNode**, Graphics::IRenderableNode**> std::_Unguarded_partition(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);
