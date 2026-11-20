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
// FUNCTION: 0x0046F8D0 std::_Med3
 template void std::_Med3(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceGreater);
