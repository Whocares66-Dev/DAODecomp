#include <algorithm>
class Transformable {};
namespace Graphics { class IRenderable : public Transformable {}; }
namespace Renderer {
class TransformDistanceLess {
public:
    float x, y, z;
    bool operator()(Transformable*, Transformable*);
};
}
// FUNCTION: 0x0045B880 std::_Insertion_sort<Graphics::IRenderable **,Renderer::TransformDistanceLess>
template void std::_Insertion_sort(Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);
