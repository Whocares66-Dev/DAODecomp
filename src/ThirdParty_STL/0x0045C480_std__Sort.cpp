#include <algorithm>
#include "Renderer/TransformDistanceLess.h"  // verified class header (tools/adopt.py)
// Heap algorithms pass a 16-byte predicate slot, copying the three coordinates.
// Keep that calling convention without changing the verified predicate layout.
struct HeapDistancePredicate {
    Renderer::TransformDistanceLess distance;
    float unused;
    HeapDistancePredicate(const HeapDistancePredicate& other) {
        distance.x = other.distance.x;
        distance.y = other.distance.y;
        distance.z = other.distance.z;
    }
    bool operator()(Transformable* a, Transformable* b) {
        return distance(a, b);
    }
};
// FUNCTION: 0x0045C480 std::_Sort<Transformable **,int,HeapDistancePredicate>
template void std::_Sort<Transformable**, int, HeapDistancePredicate>(Transformable**, Transformable**, int, HeapDistancePredicate);
