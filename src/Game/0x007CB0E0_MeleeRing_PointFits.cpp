// Candidate for 0x007CB0E0 MeleeRing::PointFits.
#include <xmmintrin.h>
#include <math.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static void Normalized(Vector3* out, const Vector3* in);
    static float Elevation(const Vector3* v);
};

namespace Pathfinding {
class World {
public:
    float GetCellHeight(int areaId, void* position);
    bool CircleClear(int areaId, void* position, float radius, bool flagA, bool flagB);
};
}

struct ClientExoApp {
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};
extern ClientExoApp* g_clientExoApp;

class MeleeRing {
public:
    Math::Vector4f centre;
    float radius;
    bool PointFits(float* point, int areaId, float radius);
};

// FUNCTION: 0x007CB0E0
bool MeleeRing::PointFits(float* point, int areaId, float radius)
{
    Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
    point[2] = world->GetCellHeight(areaId, point);
    Vector3 diff;
    Vector3 dir;
    *(__m128*)&diff = _mm_sub_ps(*(__m128*)point, *(__m128*)&centre);
    Vector3::Normalized(&dir, &diff);
    float e = fabsf(Vector3::Elevation(&dir));
    if (e <= 60.0) {
        if (world->CircleClear(areaId, point, radius, true, false)) {
            return true;
        }
    }
    return false;
}
