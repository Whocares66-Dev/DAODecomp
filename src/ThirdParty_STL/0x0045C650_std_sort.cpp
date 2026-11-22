#include "Renderer/NodePositionDistanceLess.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IRenderableNode; }

namespace std {
void __cdecl _Sort(Graphics::IRenderableNode** first, Graphics::IRenderableNode** last, int ideal, Renderer::NodePositionDistanceLess pred);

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

struct DistancePredicateCopy : Renderer::NodePositionDistanceLess {
    DistancePredicateCopy() {}
    DistancePredicateCopy(const DistancePredicateCopy& other) {
        x = other.x; y = other.y; z = other.z;
    }
};

// FUNCTION: 0x0045C650
template <>
void std::vector<Graphics::IRenderableNode*>::sort(Renderer::NodePositionDistanceLess* point)
{
    DistancePredicateCopy p;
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
    typedef void (__cdecl *SortWithCopy)(Graphics::IRenderableNode**, Graphics::IRenderableNode**, int, DistancePredicateCopy);
    reinterpret_cast<SortWithCopy>(&std::_Sort)(f, l, l - f, p);
}
