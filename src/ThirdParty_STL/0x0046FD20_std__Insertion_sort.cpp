#include <algorithm>
#include "Renderer/SOMaterialSort.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IRenderableNode; }
namespace Renderer {

class MaterialSortLess { public: bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) { return reinterpret_cast<SOMaterialSort*>(this)->Less(a,b); } };
}
// FUNCTION: 0x0046FD20 std::_Insertion_sort<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template void std::_Insertion_sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);




