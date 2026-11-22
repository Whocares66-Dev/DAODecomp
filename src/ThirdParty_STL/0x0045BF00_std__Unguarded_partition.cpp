#include <algorithm>
class Transformable { public: virtual void vf00(); };
namespace Graphics { class IRenderable : public Transformable {}; }
namespace Renderer {
class TransformDistanceLess {
public:
    float x, y, z;
    int unkC;
    TransformDistanceLess(const TransformDistanceLess& o) : x(o.x), y(o.y), z(o.z) {}
    bool operator()(Transformable*, Transformable*);
};
}
// FUNCTION: 0x0045BF00 std::_Unguarded_partition<Graphics::IRenderable**,Renderer::TransformDistanceLess>
template std::pair<Graphics::IRenderable**, Graphics::IRenderable**> std::_Unguarded_partition(Graphics::IRenderable**, Graphics::IRenderable**, Renderer::TransformDistanceLess);
