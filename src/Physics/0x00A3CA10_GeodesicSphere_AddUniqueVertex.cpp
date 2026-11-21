#include <math.h>
#include <xmmintrin.h>

class __declspec(align(16)) Vector3 {
public:
    float x, y, z;
    static void Normalized(Vector3* __restrict out, const Vector3* v);
};

class GeodesicSphere {
public:
    Vector3* vertices;
    unsigned int count;
    unsigned int AddUniqueVertex(Vector3* point);
};

// FUNCTION: 0x00A3CA10
unsigned int GeodesicSphere::AddUniqueVertex(Vector3* point)
{
    Vector3 normalized;
    Vector3::Normalized(&normalized, point);

    for (unsigned int index = 0; index < count; ++index) {
        const Vector3& vertex = vertices[index];
        if (fabsf(normalized.x - vertex.x) < 1e-06f &&
                fabsf(normalized.y - vertex.y) < 1e-06f &&
                fabsf(normalized.z - vertex.z) < 1e-06f)
            return index;
    }
    Vector3* destination = vertices + count;
    *(__m128*)destination = *(__m128*)&normalized;
    return count++;
}
