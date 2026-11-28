#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include <stdlib.h>

extern bool DAT_00B59409;

// FUNCTION: 0x00684DD0
ECBase::ECDynArray<unsigned int> CCArea::GetNearestObjectsToLocation(Vector3 *position, int typeMask, int maxCount)
{
    ECBase::ECDynArray<unsigned int> result(0);
    const Math::Vector4f *origin = reinterpret_cast<const Math::Vector4f *>(position);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    ECBase::ECDynArray<float> distances(0);
    ECBase::ECDynArray<unsigned int> ids(0);
    ids = objectIds;
    unsigned int center;
    float x = origin->x;
    if (FindObjectIndexByX(&center, x))
    {
        int offset = 1;
        int upper = 0, lower = 0;
        while (!upper || !lower)
        {
            int index = static_cast<int>(center) + offset;
            if (index < 0)
            {
                lower = 1;
                offset = abs(offset);
                continue;
            }
            if (index >= static_cast<int>(ids.InlineSize()))
            {
                upper = 1;
                offset = -abs(offset);
                continue;
            }
            const unsigned int id = ids[index];
            const unsigned int key = id;
            if (!result.VectorContains(key))
            {
                CCObject *object;
                if (objects->GetGameObject(id, reinterpret_cast<int *>(&object)) == DAT_00B59409 && object &&
                    (typeMask & (1u << (object->objectType - 1))))
                {
                    Math::Vector4f delta;
                    delta.v = _mm_sub_ps(object->position.v, origin->v);
                    float squared = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
                    float dx = object->position.x - origin->x;
                    if (static_cast<int>(distances.InlineSize()) >= maxCount)
                    {
                        double xDistance = dx;
                        if (xDistance * xDistance > *static_cast<float *>(distances.At(maxCount - 1)))
                        {
                            int step = abs(offset);
                            if (offset > 0)
                            {
                                upper = 1;
                                offset = -step;
                            }
                            else
                            {
                                lower = 1;
                                offset = step;
                            }
                        }
                    }
                    int slot = 0;
                    while (slot < static_cast<int>(distances.size()) && squared >= distances[slot])
                        ++slot;
                    distances.InsertAt(squared, slot);
                    result.InsertAt(key, slot);
                }
            }
            int magnitude = abs(offset);
            if (magnitude % 2 != (offset > 0) || upper || lower)
                offset += offset / magnitude;
            else
                offset = -offset;
        }
    }
    return result;
}
