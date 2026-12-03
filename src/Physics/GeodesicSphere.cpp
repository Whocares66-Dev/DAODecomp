// The original translation unit of the object 0x00A3C9E0..0x00A3D220 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// GeodesicSphere: the shared unit-sphere mesh (Physics::GetGeodesicSphere's
// s_sphere). Its vertex array at +0x0 has a 16-byte stride (16-aligned
// 3-vectors); +0x4 is the vertex count.

#include "GeodesicSphere.h"
#include "ECMemory/ECMemory.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include <vector>
#include "Resources.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "ECResMan/ResourceSource.h"
#include <stddef.h>

namespace
{
typedef Resources StdLayoutClass0;

typedef char StdOffset0_resource[offsetof(StdLayoutClass0, resource) == 0x0 ? 1 : -1];

} // namespace

// Literal temporaries use integer storage to preserve VC8's original /GS
// classification.
class ResourceStringTemporary
{
    int storage[7];

  public:
    __forceinline ResourceStringTemporary(const wchar_t *const &text)
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~ResourceStringTemporary()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString *operator&()
    {
        return reinterpret_cast<ECBase::ECString *>(storage);
    }
};

// FUNCTION: 0x00A3C9E0
void *GeodesicSphere::GetRandomVertex()
{
    static unsigned int s_randomSeed;
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    return (void *)(((s_randomSeed >> 0x10) & 0x7fff) % count * 0x10 + (unsigned int)vertices);
}

// The vertex array at +0x0: 16-byte, 16-aligned 3-vectors.
static __forceinline __m128 *GeodesicSphere_Vertices(const GeodesicSphere *sphere)
{
    return (__m128 *)sphere->vertices;
}

// FUNCTION: 0x00A3CA10
unsigned int GeodesicSphere::AddUniqueVertex(Vector3 *point)
{
    __declspec(align(16)) Vector3 n;
    Vector3::Normalized(&n, point);

    for (unsigned int index = 0; index < count; ++index)
    {
        const Vector3 &vertex = *(const Vector3 *)&GeodesicSphere_Vertices(this)[index];
        if (fabsf(n.x - vertex.x) < 1e-06f && fabsf(n.y - vertex.y) < 1e-06f && fabsf(n.z - vertex.z) < 1e-06f)
            return index;
    }
    GeodesicSphere_Vertices(this)[count] = *(const __m128 *)&n;
    return count++;
}

static __forceinline void GeodesicSphere_Half(Vector3 &r, const __m128 *base, int index)
{
    const Vector3 &v = *(const Vector3 *)&base[index];
    r.x = v.x * 0.5;
    r.y = v.y * 0.5;
    r.z = v.z * 0.5;
}

static __forceinline void GeodesicSphere_HalfByteOffset(Vector3 &r, const char *base, int offset)
{
    r.x = ((const Vector3 *)(base + offset))->x * 0.5;
    r.y = ((const Vector3 *)(base + offset))->y * 0.5;
    r.z = ((const Vector3 *)(base + offset))->z * 0.5;
}

static __forceinline __m128 GeodesicSphere_Add(const Vector3 &a, const Vector3 &b)
{
    return _mm_add_ps(*(const __m128 *)&a, *(const __m128 *)&b);
}

// FUNCTION: 0x00A3CAF0
void GeodesicSphere::SubdivideTriangle(int i0, int i1, int i2, void *outIndices)
{
    int o1 = i1;
    int o0 = i0;
    std::vector<int> *out = (std::vector<int> *)outIndices;

    __declspec(align(16)) union {
        float half[4];
        struct
        {
            unsigned int a, b, c;
        } indices;
    } temporary;
    __declspec(align(16)) Vector3 h1;
    int o2;
    {
        __declspec(align(16)) Vector3 mid;
        GeodesicSphere_HalfByteOffset(h1, (const char *)vertices, o1 * 16);
        GeodesicSphere_Half(*(Vector3 *)temporary.half, GeodesicSphere_Vertices(this), o0);
        *(__m128 *)&mid = GeodesicSphere_Add(*(Vector3 *)temporary.half, h1);
        temporary.indices.a = AddUniqueVertex(&mid);

        o2 = i2;
        GeodesicSphere_Half(mid, GeodesicSphere_Vertices(this), o2);
        GeodesicSphere_Half(h1, GeodesicSphere_Vertices(this), o0);
        *(__m128 *)&mid = _mm_add_ps(*(__m128 *)&h1, *(__m128 *)&mid);
        temporary.indices.b = AddUniqueVertex(&mid);
    }
    {
        __declspec(align(16)) Vector3 mid;

        GeodesicSphere_Half(h1, GeodesicSphere_Vertices(this), o2);
        GeodesicSphere_HalfByteOffset(mid, (const char *)vertices, o1 * 16);
        *(__m128 *)&mid = GeodesicSphere_Add(mid, h1);
        temporary.indices.c = AddUniqueVertex(&mid);
    }

    out->push_back(i0);
    out->push_back((int &)temporary.indices.a);
    out->push_back((int &)temporary.indices.b);
    out->push_back((int &)temporary.indices.a);
    out->push_back(i1);
    out->push_back((int &)temporary.indices.c);
    out->push_back((int &)temporary.indices.a);
    out->push_back((int &)temporary.indices.c);
    out->push_back((int &)temporary.indices.b);
    out->push_back((int &)temporary.indices.b);
    out->push_back((int &)temporary.indices.c);
    out->push_back(i2);
}

// FUNCTION: 0x00A3CD60
GeodesicSphere::GeodesicSphere(int levels)
{
    static float s_goldenRatio = (float)(((float)sqrt(5.0) + 1.0) * 0.5);

    static Vector3f s_icosahedronVertices[12] = {
        Vector3::Normalized(Vector3f(0, 1, s_goldenRatio)),  Vector3::Normalized(Vector3f(0, 1, -s_goldenRatio)),
        Vector3::Normalized(Vector3f(0, -1, s_goldenRatio)), Vector3::Normalized(Vector3f(0, -1, -s_goldenRatio)),
        Vector3::Normalized(Vector3f(1, s_goldenRatio, 0)),  Vector3::Normalized(Vector3f(1, -s_goldenRatio, 0)),
        Vector3::Normalized(Vector3f(-1, s_goldenRatio, 0)), Vector3::Normalized(Vector3f(-1, -s_goldenRatio, 0)),
        Vector3::Normalized(Vector3f(s_goldenRatio, 0, 1)),  Vector3::Normalized(Vector3f(s_goldenRatio, 0, -1)),
        Vector3::Normalized(Vector3f(-s_goldenRatio, 0, 1)), Vector3::Normalized(Vector3f(-s_goldenRatio, 0, -1))};
    static unsigned int s_icosahedronIndices[60] = {1, 4, 6, 0, 6,  4,  0,  2, 10, 0,  8, 2, 1, 3, 9, 1, 11, 3,  2, 5,
                                                    7, 3, 7, 5, 6,  10, 11, 7, 11, 10, 4, 9, 8, 5, 8, 9, 0,  10, 6, 0,
                                                    4, 8, 1, 6, 11, 1,  9,  4, 3,  11, 7, 3, 5, 9, 2, 7, 10, 2,  8, 5};
    float scale = (float)pow(4.0, (double)(float)(unsigned int)levels);
    vertices = new Vector3f[(unsigned int)scale * 10 + 2];
    memcpy(vertices, s_icosahedronVertices, sizeof(s_icosahedronVertices));
    count = 12;

    {
        ECBase::ECDynArray<unsigned int> indices(s_icosahedronIndices, 60);
        ECBase::ECDynArray<unsigned int> next(0);
        next.ReserveIfAboveSize(indices.size() * 4);
        ECBase::ECDynArray<unsigned int> *src = &indices;
        ECBase::ECDynArray<unsigned int> *dst = &next;
        for (unsigned level = 0; level < static_cast<unsigned>(levels); ++level)
        {
            unsigned int n = src->size();
            for (unsigned i = 0; i < n; i += 3)
            {
                SubdivideTriangle((*src)[i], (*src)[i + 1], (*src)[i + 2], dst);
            }
            std::swap(src, dst);
            dst->ClearStorage(false);
        }
    }
}

// From src/Resources/0x00A3D200_Resources_Resources.cpp
// FUNCTION: 0x00A3D200
Resources::Resources()
{
    reinterpret_cast<ResourceSlot *>(this)->ResourceSlot::ResourceSlot();
}

// Folded with GraphicsStructures::Array<Vector3>::~Array (0x0053E370).
GeodesicSphere::~GeodesicSphere()
{
    if (vertices != 0)
    {
        ECMemory::Free(vertices);
    }
}
