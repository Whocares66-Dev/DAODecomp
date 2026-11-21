#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SODistanceSort { public: static float __cdecl DistanceSquaredToEye(void*); };
struct CameraDistanceLess {
    bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const {
        double x = SODistanceSort::DistanceSquaredToEye(a);
        double y = SODistanceSort::DistanceSquaredToEye(b);
        return x < y;
    }
};
}
// FUNCTION: 0x0046FB60 std::_Insertion_sort<Graphics::IRenderableNode **,Renderer::CameraDistanceLess>
template void std::_Insertion_sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceLess);
