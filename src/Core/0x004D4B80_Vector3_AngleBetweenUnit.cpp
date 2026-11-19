#include <math.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float __cdecl AngleBetweenUnit(void* a, void* b);
};

// FUNCTION: 0x004D4B80
float __cdecl Vector3::AngleBetweenUnit(void* a, void* b)
{
    Vector3* va = (Vector3*)a;
    Vector3* vb = (Vector3*)b;
    float dot = va->y * vb->y + va->x * vb->x + va->z * vb->z;
    float ad = fabsf(dot);
    if (ad >= 1.0f) {
        return dot < 0.0f ? 3.1415927f : 0.0f;
    }
    return (float)acos((double)dot);
}
