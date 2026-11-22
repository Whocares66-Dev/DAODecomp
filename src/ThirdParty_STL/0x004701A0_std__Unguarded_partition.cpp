#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
class SODistanceSort { public: static float __cdecl DistanceSquaredToEye(void*); };
struct CameraDistanceLess { bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const { return SODistanceSort::DistanceSquaredToEye(a) < SODistanceSort::DistanceSquaredToEye(b); } };
}
// FUNCTION: 0x004701A0 std::_Unguarded_partition<Graphics::IRenderableNode **,Renderer::CameraDistanceLess>
template std::pair<Graphics::IRenderableNode**, Graphics::IRenderableNode**> std::_Unguarded_partition(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceLess);
