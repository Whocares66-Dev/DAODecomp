#include <algorithm>
#include "Renderer/NodePositionDistanceLess.h"
namespace Graphics {
class IRenderableNode : public Renderer::Node {};
}

// Partition passes only the three position coordinates to the median helper.
template<class Predicate>
struct PositionOnly : Predicate {
    PositionOnly(const PositionOnly& other) {
        this->x = other.x;
        this->y = other.y;
        this->z = other.z;
    }
};

// FUNCTION: 0x0045B930 std::_Unguarded_partition<Graphics::IRenderableNode **,Renderer::NodePositionDistanceLess>
template std::pair<Graphics::IRenderableNode**,Graphics::IRenderableNode**> std::_Unguarded_partition(Graphics::IRenderableNode**, Graphics::IRenderableNode**, PositionOnly<Renderer::NodePositionDistanceLess>);
