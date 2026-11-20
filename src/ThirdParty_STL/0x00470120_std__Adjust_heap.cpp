#include <algorithm>
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
class SOMaterialSort { public: bool Less(void*, void*) const; };
struct MaterialSortLess : SOMaterialSort {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return Less(a, b); }
};
}
// FUNCTION: 0x00470120 std::_Adjust_heap
template void std::_Adjust_heap(Graphics::IRenderableNode**, int, int, Graphics::IRenderableNode*, Renderer::MaterialSortLess);
