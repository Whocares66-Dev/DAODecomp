#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SODistanceSort { public: static float DistanceSquaredToEye(void*); };
struct CameraDistanceGreater {
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const {
        return SODistanceSort::DistanceSquaredToEye(a) > SODistanceSort::DistanceSquaredToEye(b);
    }
};
}
// FUNCTION: 0x00470080 std::_Adjust_heap
template void std::_Adjust_heap(Graphics::IRenderableNode**, int, int, Graphics::IRenderableNode*, Renderer::CameraDistanceGreater);
