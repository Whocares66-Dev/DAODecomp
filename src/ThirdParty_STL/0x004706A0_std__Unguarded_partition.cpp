#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SOMaterialSort { public: bool Less(Graphics::IRenderableNode*, Graphics::IRenderableNode*) const; };
struct MaterialSortLess : SOMaterialSort {
 bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return Less(a,b); }
};
}
// FUNCTION: 0x004706A0 std::_Unguarded_partition<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template std::pair<Graphics::IRenderableNode**, Graphics::IRenderableNode**> std::_Unguarded_partition(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);
