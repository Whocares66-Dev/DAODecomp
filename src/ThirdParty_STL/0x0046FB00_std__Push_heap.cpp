// Candidate for 0x0046FB00 std::_Push_heap<Graphics::IRenderableNode **,int,Graphics::IRenderableNode *,Renderer::MaterialSortLess>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

// FUNCTION: 0x0046FB00 std::_Push_heap<Graphics::IRenderableNode **,int,Graphics::IRenderableNode *,Renderer::MaterialSortLess>
#include <algorithm>
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
class SOMaterialSort { public: bool Less(void*, void*) const; };
struct MaterialSortLess : SOMaterialSort {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const {
        return Less(a, b);
    }
};
}
template void std::_Push_heap<Graphics::IRenderableNode**, int, Graphics::IRenderableNode*, Renderer::MaterialSortLess>(Graphics::IRenderableNode**, int, int, Graphics::IRenderableNode*, Renderer::MaterialSortLess);
