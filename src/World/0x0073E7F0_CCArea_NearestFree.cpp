#include "CCArea.h"
#include "MovementPath.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include <fvec.h>

// FUNCTION: 0x0073E7F0
int CCArea::NearestFree(const Math::Vector4f* pos, const Math::Vector4f* dir, float radius, MovementPath* path, int reachable, Math::Vector4f* out)
{
    struct {
        Math::Vector4f* volatile destination;
        float distance;
    } search;
    search.destination = out;
    if (path == 0 || out == 0) {
        return 0;
    }
    Math::Vector4f candidate;
    candidate.x = dir->x;
    candidate.y = dir->y;
    candidate.z = 0.0f;
    __declspec(align(16)) Vector3 heading;
    Vector3::Normalized(&heading, reinterpret_cast<const Vector3*>(&candidate));
    float halfCell = GetGridCellSize() * 0.5;
    Math::Vector4f delta;
    delta.x = halfCell * heading.x;
    delta.y = halfCell * heading.y;
    delta.z = halfCell * heading.z;
    candidate.v = _mm_add_ps(pos->v, delta.v);
    candidate.z = GetGroundHeight(&candidate.x);
    if (IsLocationSafe(&candidate, path, false) == 1) {
        search.destination->v = candidate.v;
        return 1;
    }
    if (halfCell <= 0.0f) {
        search.destination->v = candidate.v;
        return 0;
    }
    {
        Math::Vector4f lateral;
        lateral.y = -heading.x;
        search.distance = halfCell;
        const double limit = radius;
        if (limit >= search.distance) {
            do {
                struct { float forwardZ; float forwardX; } row;
                int halfWidth = (int)((search.distance + 0.01) / halfCell);
                int index = -halfWidth;
                if (index <= halfWidth) {
                    row.forwardX = static_cast<volatile float&>(heading.x) * search.distance;
                    float forwardY = static_cast<volatile float&>(heading.y) * search.distance;
                    row.forwardZ = heading.z * search.distance;
                    do {
                        F32vec4 origin(pos->v);
                        float offset = (float)index;
                        Math::Vector4f side;
                        side.x = static_cast<volatile float&>(heading.y) * offset;
                        side.y = static_cast<volatile float&>(lateral.y) * offset;
                        side.z = offset * 0.0f;
                        Math::Vector4f forward;
                        forward.x = row.forwardX;
                        forward.y = forwardY;
                        forward.z = row.forwardZ;
                        candidate.v = (origin += F32vec4(forward.v)) + F32vec4(side.v);
                        candidate.z = GetGridHeightAt(&candidate);
                        if (IsLocationSafe(&candidate, path, false) == 1) {
                            candidate.z = GroundHeight(&candidate, 0, 0);
                            search.destination->v = candidate.v;
                            return 1;
                        }
                    } while (++index <= halfWidth);
                }
                search.distance = search.distance + halfCell;
            } while (search.distance <= limit);
        }
        return GetSafeLocation(pos, static_cast<volatile float&>(radius), path, reachable, search.destination, true, 0, 0.0f);
    }
}
