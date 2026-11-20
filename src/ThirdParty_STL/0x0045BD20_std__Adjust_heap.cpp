#include <algorithm>
class Transformable {};
namespace Graphics { class IRenderable : public Transformable {}; }
namespace Renderer {
class TransformDistanceLess {
public:
    float x, y, z, padding;
    TransformDistanceLess(const TransformDistanceLess& a) : x(a.x), y(a.y), z(a.z) {}
    __declspec(noinline) bool operator()(Transformable* a, Transformable* b) { return a < b; }
};
}
// FUNCTION: 0x0045BD20 std::_Adjust_heap<Graphics::IRenderable **,int,Graphics::IRenderable *,Renderer::TransformDistanceLess>
template void std::_Adjust_heap(Graphics::IRenderable**, int, int, Graphics::IRenderable*, Renderer::TransformDistanceLess);

