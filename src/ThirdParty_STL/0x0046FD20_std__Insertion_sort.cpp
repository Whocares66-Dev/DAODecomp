#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SOMaterialSort { public: bool Less(void*, void*); };
class MaterialSortLess { public: SOMaterialSort sort; bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) { return sort.Less(a,b); } };
}
// FUNCTION: 0x0046FD20 std::_Insertion_sort<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template void std::_Insertion_sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);
