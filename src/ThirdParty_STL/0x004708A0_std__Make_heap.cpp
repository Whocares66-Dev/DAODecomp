#include <algorithm>
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
struct CameraDistanceGreater {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return a->unk0 > b->unk0; }
};
}
// FUNCTION: 0x004708A0 std::_Make_heap<Graphics::IRenderableNode **,Renderer::CameraDistanceGreater>
template void std::_Make_heap<Graphics::IRenderableNode**, int, Graphics::IRenderableNode*, Renderer::CameraDistanceGreater>(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceGreater, int*, Graphics::IRenderableNode**);
