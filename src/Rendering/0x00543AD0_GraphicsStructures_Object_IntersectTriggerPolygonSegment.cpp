#include "GraphicsStructures/Object.h"
#include <xmmintrin.h>
#include "GraphicsStructures/TriggerSubObject.h"

namespace Geometry {
int __cdecl SegmentIntersectsPolygon(void* verts, int count, void* a, void* b, void* outPoint, void* outNormal);
}

// FUNCTION: 0x00543AD0
int GraphicsStructures::Object::IntersectTriggerPolygonSegment(void* start, void* endInOut, void* outHit, void* unused, void* outNormal)
{
    unsigned int index = 0;
    if (triggerSubObject->triangleCorners.size > 0) {
        do {
            int hit = Geometry::SegmentIntersectsPolygon(&triggerSubObject->triangleCorners[index], 3, start, endInOut, endInOut, outNormal);
            if (hit) {
                *(__m128*)outHit = *(__m128*)endInOut;
                return hit;
            }
            index += 3;
        } while (index < triggerSubObject->triangleCorners.size);
    }
    return 0;
}