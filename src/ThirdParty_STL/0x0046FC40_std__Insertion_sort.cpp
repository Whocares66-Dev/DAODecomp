#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SODistanceSort { public: static float __cdecl DistanceSquaredToEye(void*); };
struct CameraDistanceGreater {
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const {
        return SODistanceSort::DistanceSquaredToEye(a) > SODistanceSort::DistanceSquaredToEye(b);
    }
};
}
// FUNCTION: 0x0046FC40 std::_Insertion_sort<Graphics::IRenderableNode **,Renderer::CameraDistanceGreater>
template void std::_Insertion_sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceGreater);
