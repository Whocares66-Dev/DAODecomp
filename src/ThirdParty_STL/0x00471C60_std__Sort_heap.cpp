#include <algorithm>
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
struct MaterialSortLess {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const;
};
}
// FUNCTION: 0x00471C60 std::_Sort_heap<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template void std::_Sort_heap<Graphics::IRenderableNode**, Renderer::MaterialSortLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);
