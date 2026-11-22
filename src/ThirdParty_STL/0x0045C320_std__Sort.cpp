#include <algorithm>
#include "Renderer/NodePositionDistanceLess.h"
namespace Graphics { class IRenderableNode : public Renderer::Node {}; }

// Sort copies the position while leaving the unused fourth word untouched.
template<class Predicate>
class PositionOnly : public Predicate {
public:
    PositionOnly() {}
    PositionOnly(const PositionOnly& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    PositionOnly& operator=(const PositionOnly& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
// FUNCTION: 0x0045C320 std::_Sort<Graphics::IRenderableNode **,int,Renderer::NodePositionDistanceLess>
template void std::_Sort(Graphics::IRenderableNode**, Graphics::IRenderableNode**, int, PositionOnly<Renderer::NodePositionDistanceLess>);
