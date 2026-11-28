#include <windows.h>
#include <xmmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

struct __declspec(align(16)) Vec4f
{
    float x, y, z, w;
};

struct MovementPath;

struct __declspec(align(16)) Vector3
{
    float x, y, z, w;
    Vector3()
    {
    }
    __forceinline Vector3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    static Vector3 Normalized(const Vector3 &v);
    static Vector3 RotateAboutAxis(const Vector3 &v, const Vector3 &axis, float angle);
    static __forceinline Vector3 &UnitZ()
    {
        static Vector3 s_vector(0.0f, 0.0f, 1.0f);
        return s_vector;
    }
};

extern unsigned int g_randomSymmetricSeed;

__forceinline int Minimum(int a, int b)
{
    return a < b ? (_ReadWriteBarrier(), a) : (_ReadWriteBarrier(), b);
}

__forceinline int RandomRange(int low, int high)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int value = (int)(g_randomSymmetricSeed >> 16 & 0x7fff);
    return value % (high - low + 1) + low;
}

class CCArea
{
  public:
    float GetGridCellSize();
    float GetGridHeightAt(const Vec4f *position);
    int IsLocationSafe(Vec4f *position, MovementPath *path, bool testCreatures);
    bool IsSegmentClearExceptMover(const Vec4f *from, const Vec4f *to, MovementPath *path, bool excludeCreatures);
    float GroundHeight(Vec4f *position, void *found, void *outPoint);
    bool FanSearch(const Vec4f *start, const Vector3 *direction, float maxDistance, MovementPath *path, Vec4f *result);
};

// FUNCTION: 0x0073DF70
bool CCArea::FanSearch(const Vec4f *start, const Vector3 *direction, float maxDistance, MovementPath *path,
                       Vec4f *result)
{
    if (!path)
    {
        _ReadBarrier();
        return false;
    }

    float radialStep = GetGridCellSize() * 0.5;
    float zero = 0.0f;
    if (radialStep <= zero)
    {
        *(__m128 *)result = *(const __m128 *)start;
        _ReadBarrier();
        return false;
    }

    Vector3 forward = Vector3::Normalized(Vector3(direction->x, direction->y, zero));
    float initialRadius = maxDistance >= radialStep ? radialStep : maxDistance;
    float y = start->y;
    float x = start->x;
    float z = GetGridHeightAt(start);
    Vec4f origin;
    origin.x = x;
    origin.y = y;
    origin.z = z;

    float radius = initialRadius;
    double limit = maxDistance;
    if (!(radius <= maxDistance))
    {
        _ReadBarrier();
        return false;
    }

    const double stepNumerator = radialStep * 360.0;
    const double degreesToRadians = 0.017453279346227646;
    for (;;)
    {
        int rawStep = (int)(stepNumerator / (radius * 8.0));
        int angularStep = max(5, Minimum(120, rawStep));
        int jitter = RandomRange(-45, 14);
        int angle = 0;
        do
        {
            float offset = (float)jitter;
            Vector3 rotated =
                Vector3::RotateAboutAxis(forward, Vector3::UnitZ(), (double)angle * degreesToRadians + offset);
            Vec4f delta;
            delta.x = radius * rotated.x;
            delta.y = rotated.y * radius;
            delta.z = radius * rotated.z;
            Vec4f point;
            *(__m128 *)&point = _mm_add_ps(*(__m128 *)&origin, *(__m128 *)&delta);
            if (IsLocationSafe(&point, path, false))
            {
                point.z = GetGridHeightAt(&point);
                if (IsSegmentClearExceptMover(&origin, &point, path, true))
                {
                    point.z = GroundHeight(&point, 0, 0);
                    *(__m128 *)result = *(__m128 *)&point;
                    return true;
                }
            }
            if (angle > 5)
            {
                Vector3 opposite =
                    Vector3::RotateAboutAxis(forward, Vector3::UnitZ(), offset - (double)angle * degreesToRadians);
                Vec4f otherDelta;
                otherDelta.x = radius * opposite.x;
                otherDelta.y = radius * opposite.y;
                otherDelta.z = radius * opposite.z;
                Vec4f otherPoint;
                *(__m128 *)&otherPoint = _mm_add_ps(*(__m128 *)&otherDelta, *(__m128 *)&origin);
                if (IsLocationSafe(&otherPoint, path, false))
                {
                    otherPoint.z = GetGridHeightAt(&otherPoint);
                    if (IsSegmentClearExceptMover(&origin, &otherPoint, path, true))
                    {
                        otherPoint.z = GroundHeight(&otherPoint, 0, 0);
                        *(__m128 *)result = *(__m128 *)&otherPoint;
                        return true;
                    }
                }
            }
            angle += angularStep;
        } while (angle < 180);
        radius += radialStep;
        if (!(radius <= limit))
        {
            _ReadWriteBarrier();
            return false;
        }
    }
}
