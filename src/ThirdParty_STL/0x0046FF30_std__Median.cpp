#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SOMaterialSort { public: bool Less(Graphics::IRenderableNode*, Graphics::IRenderableNode*) const; };
struct MaterialSortLess : SOMaterialSort {
 bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return Less(a,b); }
};
}
// FUNCTION: 0x0046FF30 std::_Median<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template void std::_Median<Graphics::IRenderableNode**, Renderer::MaterialSortLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);
