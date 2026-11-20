// Candidate for 0x0046F970 std::_Med3<Graphics::IRenderableNode **,Renderer::MaterialSortLess>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <algorithm>

namespace Graphics {
class IRenderableNode;
}

namespace Renderer {
class SOMaterialSort {
public:
    bool Less(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const;
};
struct MaterialSortLess : SOMaterialSort {
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return Less(a, b); }
};
}

// FUNCTION: 0x0046F970 std::_Med3<Graphics::IRenderableNode **,Renderer::MaterialSortLess>
template void std::_Med3<Graphics::IRenderableNode**, Renderer::MaterialSortLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::MaterialSortLess);

