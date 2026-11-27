// GeodesicSphere: the shared unit-sphere mesh (Physics::GetGeodesicSphere's
// s_sphere). Its vertex array at +0x0 has a 16-byte stride (16-aligned
// 3-vectors); +0x4 is the vertex count.

#include "GeodesicSphere.h"
#include "Math/Vector3.h"
#include <math.h>
#include <xmmintrin.h>
#include <vector>

// FUNCTION: 0x00A3C9E0
void *GeodesicSphere::GetRandomVertex() {
  static unsigned int s_randomSeed;
  s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
  return (void *)(((s_randomSeed >> 0x10) & 0x7fff) % count * 0x10 +
                  (unsigned int)vertices);
}

// The vertex array at +0x0: 16-byte, 16-aligned 3-vectors.
static __forceinline __m128 *
GeodesicSphere_Vertices(const GeodesicSphere *sphere) {
  return (__m128 *)sphere->vertices;
}

// FUNCTION: 0x00A3CA10
unsigned int GeodesicSphere::AddUniqueVertex(Vector3 *point) {
  __declspec(align(16)) Vector3 n;
  Vector3::Normalized(&n, point);

  for (unsigned int index = 0; index < count; ++index) {
    const Vector3 &vertex =
        *(const Vector3 *)&GeodesicSphere_Vertices(this)[index];
    if (fabsf(n.x - vertex.x) < 1e-06f && fabsf(n.y - vertex.y) < 1e-06f &&
        fabsf(n.z - vertex.z) < 1e-06f)
      return index;
  }
  GeodesicSphere_Vertices(this)[count] = *(const __m128 *)&n;
  return count++;
}

static __forceinline void GeodesicSphere_Half(Vector3 &r, const __m128 *base,
                                              int index) {
  const Vector3 &v = *(const Vector3 *)&base[index];
  r.x = v.x * 0.5;
  r.y = v.y * 0.5;
  r.z = v.z * 0.5;
}

static __forceinline void
GeodesicSphere_HalfByteOffset(Vector3 &r, const char *base, int offset) {
  r.x = ((const Vector3 *)(base + offset))->x * 0.5;
  r.y = ((const Vector3 *)(base + offset))->y * 0.5;
  r.z = ((const Vector3 *)(base + offset))->z * 0.5;
}

static __forceinline __m128 GeodesicSphere_Add(const Vector3 &a,
                                               const Vector3 &b) {
  return _mm_add_ps(*(const __m128 *)&a, *(const __m128 *)&b);
}

// FUNCTION: 0x00A3CAF0
void GeodesicSphere::SubdivideTriangle(int i0, int i1, int i2,
                                       void *outIndices) {
  int o1 = i1;
  int o0 = i0;
  std::vector<int> *out = (std::vector<int> *)outIndices;

  __declspec(align(16)) union {
    float half[4];
    struct {
      unsigned int a, b, c;
    } indices;
  } temporary;
  __declspec(align(16)) Vector3 h1;
  int o2;
  {
    __declspec(align(16)) Vector3 mid;
    GeodesicSphere_HalfByteOffset(h1, (const char *)vertices, o1 * 16);
    GeodesicSphere_Half(*(Vector3 *)temporary.half,
                        GeodesicSphere_Vertices(this), o0);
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
