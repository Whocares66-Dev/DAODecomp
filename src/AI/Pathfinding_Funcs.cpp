#include <xmmintrin.h>

// From src/AI/0x00A4BAA0_Pathfinding_IsObtuseTurn.cpp
namespace Pathfinding
{
bool __stdcall IsObtuseTurn(int x1, int y1, int x2, int y2, int x3, int y3);
}

// FUNCTION: 0x00A4BAA0
bool __stdcall Pathfinding::IsObtuseTurn(int x1, int y1, int x2, int y2, int x3, int y3)
{
    return (y2 - y3) * (y2 - y3) + (x2 - x3) * (x2 - x3) + (y1 - y2) * (y1 - y2) + (x1 - x2) * (x1 - x2) <
           (y1 - y3) * (y1 - y3) + (x1 - x3) * (x1 - x3);
}

// From src/AI/0x00A4BB00_Pathfinding_IsObtuseTurn.cpp
namespace Pathfinding
{
int __stdcall IsObtuseTurn(float *a, float *b, float *c);
}

// FUNCTION: 0x00A4BB00
int __stdcall Pathfinding::IsObtuseTurn(float *a, float *b, float *c)
{
    float *pc = c;
    float d = (a[1] - b[1]) * (a[1] - b[1]) + (a[0] - b[0]) * (a[0] - b[0]);
    float s = (pc[1] - b[1]) * (pc[1] - b[1]) + (pc[0] - b[0]) * (pc[0] - b[0]);
    float r = (a[0] - pc[0]) * (a[0] - pc[0]) + (a[1] - pc[1]) * (a[1] - pc[1]);
    if (s + d < r)
    {
        return 1;
    }
    return 0;
}

// From src/AI/0x00A4C140_Pathfinding_IsGentleTurn.cpp
struct Vector3;

struct Point3
{
    float x, y, z;
    __forceinline Point3 &operator=(const Vector3 &direction);
};

namespace Pathfinding
{
int __stdcall IsGentleTurn(int x1, int y1, int x2, int y2, int x3, int y3);
}

struct __declspec(align(16)) Vector3
{
    union {
        __m128 lanes;
        struct
        {
            float x, y, z, w;
        };
    };
    __forceinline explicit Vector3(const Point3 &point)
    {
        CopyXYZ(point);
    }
    __forceinline Vector3()
    {
    }
    __forceinline Vector3 operator-(const Vector3 &other) const;
    Vector3 &CopyXYZ(const Point3 &src);
    static Vector3 Normalized(const Vector3 &v);
};

__forceinline Vector3 Vector3::operator-(const Vector3 &other) const
{
    Vector3 diff;
    diff.lanes = _mm_sub_ps(lanes, other.lanes);
    return diff;
}

__forceinline Point3 &Point3::operator=(const ::Vector3 &v)
{
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
}

__forceinline Vector3 Difference(const Vector3 &left, const Vector3 &right)
{
    Vector3 result;
    result.lanes = _mm_sub_ps(left.lanes, _mm_load_ps(&right.x));
    return result;
}

__forceinline __m128 LoadPoint(const Point3 &p)
{
    return Vector3(p).lanes;
}

// FUNCTION: 0x00A4C140
int __stdcall Pathfinding::IsGentleTurn(int x1, int y1, int x2, int y2, int x3, int y3)
{
    Point3 start = {static_cast<float>(x1), static_cast<float>(y1), 0.0f};
    Point3 center = {static_cast<float>(x2), static_cast<float>(y2), 0.0f};
    Point3 end = {static_cast<float>(x3), static_cast<float>(y3), 0.0f};

    start = ::Vector3::Normalized(Difference(::Vector3(start), ::Vector3(center)));
    {
        ::Vector3 displacement;
        displacement.lanes = _mm_sub_ps(LoadPoint(end), LoadPoint(center));
        end = ::Vector3::Normalized(displacement);
    }
    ::Vector3 turn = ::Vector3(start) - ::Vector3(end);
    float lengthSquared = turn.x * turn.x + turn.y * turn.y + turn.z * turn.z;
    if (lengthSquared < 1.0f)
        return 1;
    return 0;
}
