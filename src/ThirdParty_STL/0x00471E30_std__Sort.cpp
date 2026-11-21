#include <algorithm>
namespace Graphics { class IRenderableNode { public: int unk0; }; }
namespace Renderer {
struct CameraDistanceGreater {
    unsigned char unk0;
    bool operator()(Graphics::IRenderableNode* const& a, Graphics::IRenderableNode* const& b) const { return a->unk0 > b->unk0; }
};
}
// FUNCTION: 0x00471E30 std::_Sort
template void std::_Sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, int, Renderer::CameraDistanceGreater);
