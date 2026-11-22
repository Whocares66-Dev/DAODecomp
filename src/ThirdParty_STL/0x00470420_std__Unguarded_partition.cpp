#include <algorithm>
namespace Graphics { class IRenderableNode; }
namespace Renderer {
struct SODistanceSort { static float __cdecl DistanceSquaredToEye(void*); };
struct CameraDistanceGreater {
 bool operator()(Graphics::IRenderableNode* a, Graphics::IRenderableNode* b) const {
  return SODistanceSort::DistanceSquaredToEye(a) > SODistanceSort::DistanceSquaredToEye(b);
 }
};
}
// FUNCTION: 0x00470420 std::_Unguarded_partition<Graphics::IRenderableNode **,Renderer::CameraDistanceGreater>
template std::pair<Graphics::IRenderableNode**, Graphics::IRenderableNode**> std::_Unguarded_partition(Graphics::IRenderableNode**, Graphics::IRenderableNode**, Renderer::CameraDistanceGreater);
