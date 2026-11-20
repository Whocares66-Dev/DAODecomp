#include <algorithm>

namespace Graphics {
class IRenderableNode {
public:
    int unk0;
};
}

namespace Renderer {
struct CameraDistanceLess {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const {
        return a->unk0 < b->unk0;
    }
};
}

// FUNCTION: 0x00470860 std::_Make_heap<Graphics::IRenderableNode **,Renderer::CameraDistanceLess>
template void std::_Make_heap<Graphics::IRenderableNode**, int, Graphics::IRenderableNode*, Renderer::CameraDistanceLess>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceLess, int*, Graphics::IRenderableNode**);
