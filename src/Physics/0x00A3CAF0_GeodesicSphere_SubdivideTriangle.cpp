#include <xmmintrin.h>

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

struct Vector3;

class GeodesicSphere {
public:
    Vector3* vertices;  // +0
    unsigned int AddUniqueVertex(Vector3* point);
    void SubdivideTriangle(int i0, int i1, int i2, void* outIndices);
};

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
};

__forceinline void Half(Vector3& r, Vector3* base, int offset)
{
    r.x = base[offset].x * 0.5;
    r.y = base[offset].y * 0.5;
    r.z = base[offset].z * 0.5;
}

__forceinline void HalfByteOffset(Vector3& r, char* base, int offset)
{
    r.x = ((Vector3*)(base + offset))->x * 0.5;
    r.y = ((Vector3*)(base + offset))->y * 0.5;
    r.z = ((Vector3*)(base + offset))->z * 0.5;
}

__forceinline Vector3 operator+(const Vector3& a, const Vector3& b)
{
    Vector3 r;
    *(__m128*)&r = _mm_add_ps(*(__m128*)&a, *(__m128*)&b);
    return r;
}

// FUNCTION: 0x00A3CAF0
void GeodesicSphere::SubdivideTriangle(int i0, int i1, int i2, void* outIndices)
{
    int o1 = i1;
    int o0 = i0;
    std::vector<int>* out = (std::vector<int>*)outIndices;

    union { Vector3 half; struct { unsigned int a, b, c; } indices; } temporary;
    Vector3 h1;
    int o2;
    {
    Vector3 mid;
    HalfByteOffset(h1, (char*)vertices, o1 * 16);
    Half(temporary.half, vertices, o0);
    mid = temporary.half + h1;
    temporary.indices.a = AddUniqueVertex(&mid);

    o2 = i2;
    Half(mid, vertices, o2);
    Half(h1, vertices, o0);
    *(__m128*)&mid = _mm_add_ps(*(__m128*)&h1, *(__m128*)&mid);
    temporary.indices.b = AddUniqueVertex(&mid);
    }
    {
    Vector3 mid;

    Half(h1, vertices, o2);
    HalfByteOffset(mid, (char*)vertices, o1 * 16);
    mid = mid + h1;
    temporary.indices.c = AddUniqueVertex(&mid);
    }

    out->push_back(i0);
    out->push_back((int&)temporary.indices.a);
    out->push_back((int&)temporary.indices.b);
    out->push_back((int&)temporary.indices.a);
    out->push_back(i1);
    out->push_back((int&)temporary.indices.c);
    out->push_back((int&)temporary.indices.a);
    out->push_back((int&)temporary.indices.c);
    out->push_back((int&)temporary.indices.b);
    out->push_back((int&)temporary.indices.b);
    out->push_back((int&)temporary.indices.c);
    out->push_back(i2);
}


