#include "Renderer/NodePositionDistanceLess.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IRenderableNode; }

// Copy the three position coordinates; the inherited fourth word is unused.
struct DistanceSortPredicate : Renderer::NodePositionDistanceLess {
    DistanceSortPredicate() {}
    DistanceSortPredicate(const DistanceSortPredicate& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

namespace std {
void __cdecl _Sort(Graphics::IRenderableNode** first, Graphics::IRenderableNode** last, int ideal, DistanceSortPredicate pred);

template <class T>
class vector {
public:
    void sort(Renderer::NodePositionDistanceLess* point);
private:
    int unk0;
    T* first;
    T* last;
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0045C5E0
template <>
void std::vector<Graphics::IRenderableNode*>::sort(Renderer::NodePositionDistanceLess* point)
{
    DistanceSortPredicate p;
    p.x = point->x;
    p.y = point->y;
    p.z = point->z;
    Graphics::IRenderableNode** l = last;
    if (first > l) {
        _invalid_parameter_noinfo();
    }
    Graphics::IRenderableNode** f = first;
    if (f > last) {
        _invalid_parameter_noinfo();
    }
    std::_Sort(f, l, l - f, p);
}
