#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
};

namespace Math { class CollisionOutputParameter; }

class CCArea {
public:
    float GetGridClearance(int unused);
    bool RaycastAllSegmentWalk(const Vector3* from, const Vector3* to, Vector3* firstHit, Vector3* hit, Math::CollisionOutputParameter* collision);
    float GroundHeight(const Vector3* pos, bool* found, Vector3* outPoint);
    int WalkSegment(const Vector3& start, const Vector3& end, float height, Math::CollisionOutputParameter* collision);
};

__forceinline bool Within(float target, double hit) { return target - (double)1e-6f <= hit && hit <= target + (double)1e-6f; }

// FUNCTION: 0x00685790
int CCArea::WalkSegment(const Vector3& start, const Vector3& end, float height, Math::CollisionOutputParameter* collision)
{
    Vector3 firstHit;
    Vector3 hit;
    Vector3 pos;
    Vector3 target;
    float clearance;
    int done = 0;
    bool found = done != 0;

    pos.x = start.x;
    pos.y = start.y;
    pos.z = start.z;
    target.x = end.x;
    target.y = end.y;
    target.z = end.z;
    hit.x = 0.0f;
    hit.y = 0.0f;

    int result = 1;
    for (;;) {
    retry:
        _ReadWriteBarrier();
        if (done) break;
        double startZ = *(volatile float*)&pos.z;
        double raise = *(volatile float*)&height;
        pos.z = startZ + raise;
        target.z = raise + raise + target.z;
        target.z = GroundHeight(&target, &found, reinterpret_cast<Vector3*>(done));
        if (!found) {
            target.z = end.z;
        }
        target.z = target.z + height;
        clearance = GetGridClearance((int)&pos);
        if (pos.z < target.z && target.z - pos.z > clearance) {
            target.z = clearance + pos.z;
        }
        if (!RaycastAllSegmentWalk(&pos, &target, &firstHit, &hit, collision)) {
            result = -1;
            break;
        }
        if (!(Within(target.x, hit.x) && Within(target.y, hit.y))) goto retry;
        done = 1;
        _ReadWriteBarrier();
    }
    return result;
}
