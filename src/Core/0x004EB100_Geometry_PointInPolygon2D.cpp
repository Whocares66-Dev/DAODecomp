#include <xmmintrin.h>
#include <math.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}
namespace ECBase {
template<class T> class ECStaticArray { public: static T s_default; };
}
typedef Math::Vector4f Vec4f;

struct __declspec(align(16)) Vec3a {
    float x, y, z;
    Vec3a() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct Polygon {
    Vec4f* points;
    unsigned count;
};

class Geometry {
public:
    static bool PointInPolygon2D(float* point, void* polygon);
};

class Vector3 {
public:
    static float __cdecl AngleBetweenRadians(void* a, void* b);
};



// FUNCTION: 0x004EB100
bool Geometry::PointInPolygon2D(float* point, void* polygon)
{
    Polygon* poly = (Polygon*)polygon;
    unsigned n = poly->count;
    if (n < 3) return false;
    {
        float sum = 0.0f;
        unsigned i = 0;
        Vec3a a;
        Vec3a b;
        if (i < n) {
            int off = 0;
            do {
                unsigned cnt = poly->count;
                a.x = ((i >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default : (Vec4f*)((char*)poly->points + off))->x - point[0];
                a.y = ((i >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default : (Vec4f*)((char*)poly->points + off))->y - point[1];
                unsigned j = (i + 1) % n;
                b.x = ((j >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default : &poly->points[j])->x - point[0];
                b.y = ((j >= cnt) ? &ECBase::ECStaticArray<Math::Vector4f>::s_default : &poly->points[j])->y - point[1];
                sum = Vector3::AngleBetweenRadians(&a, &b) + sum;
                off += 0x10;
                ++i;
            } while (i < n);
        }
        float s = fabs(sum);
        if (s < 3.1415927410125732) return false;
        return true;
    }
    return false;
}
