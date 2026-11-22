#include <xmmintrin.h>
#include "GraphicsStructures/TriggerSubObject.h"  // verified class header (tools/adopt.py)

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void* At(unsigned int index);
    int pad0;
    unsigned int count;
};
}

namespace Geometry {
int __cdecl SegmentIntersectsPolygon(void* verts, int count, void* a, void* b, void* outPoint, void* outNormal);
}

namespace GraphicsStructures {
class Object {
public:
    int IntersectTriggerPolygonSegment(void* start, void* endInOut, void* outHit, void* unused, void* outNormal);
private:
    int pad0[0x248 / 4];
    TriggerSubObject* triggerSubObject;
};
}

// FUNCTION: 0x00543AD0
int GraphicsStructures::Object::IntersectTriggerPolygonSegment(void* start, void* endInOut, void* outHit, void* unused, void* outNormal)
{
    unsigned int index = 0;
    if (triggerSubObject->triangleCorners.size > 0) {
        do {
            int hit = Geometry::SegmentIntersectsPolygon(((ECBase::ECDynArray<Math::Vector4f>*)&triggerSubObject->triangleCorners)->At(index), 3, start, endInOut, endInOut, outNormal);
            if (hit) {
                *(__m128*)outHit = *(__m128*)endInOut;
                return hit;
            }
            index += 3;
        } while (index < triggerSubObject->triangleCorners.size);
    }
    return 0;
}
