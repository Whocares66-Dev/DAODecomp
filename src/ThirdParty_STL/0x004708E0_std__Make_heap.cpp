#include <algorithm>
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
struct MaterialSortLess {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const;
};
}
// FUNCTION: 0x004708E0 std::_Make_heap<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template void std::_Make_heap<Graphics::IRenderableNode**, int, Graphics::IRenderableNode*, Renderer::MaterialSortLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess, int*, Graphics::IRenderableNode**);
