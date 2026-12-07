#pragma once
// Geometry: free functions (no this, no vftable, no RTTI) the library files as
// Geometry::*; signatures and calling conventions from the matched definitions
// (src/Core/0x004EAE80..0x004EED50, 0x0074BBC0, 0x008220D0). The vector
// parameters are 16-byte vectors read with SSE loads (Math::Vector4f);
// SegmentIntersection2D takes 2-float points.
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
template <class T> class FixedArray;

namespace Geometry
{
unsigned char ComputeOutcode(const Math::Vector4f *point, const Math::Vector4f *boxMax,
                             const Math::Vector4f *boxMin); // 0x004EAE80
int FootOnSegment(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *c,
                  float *outDist2); // 0x004EAF10
int PointWithinRadius2D(const Math::Vector4f *a, const Math::Vector4f *b,
                        float r); // 0x004EB010
bool PointInTriangle(Math::Vector4f *p, Math::Vector4f *a, Math::Vector4f *b,
                     Math::Vector4f *c);            // 0x004EB070
bool PointInPolygon2D(float *point, FixedArray<Math::Vector4f> *polygon); // 0x004EB100
bool SegmentMeetsCircle(const Math::Vector4f *a, const Math::Vector4f *b, const Math::Vector4f *c,
                        float r); // 0x004EB240
int WithinRadius2D(const Math::Vector4f *a, float ra, const Math::Vector4f *b,
                   float rb); // 0x004EB340
bool InCone2D(const Math::Vector4f *pointPosition, float radius, const Math::Vector4f *coneOrigin,
              const Math::Vector4f *coneDirection, float angle, float reach); // 0x004EB3B0
bool ClipSegmentToAABB(const Math::Vector4f *from, const Math::Vector4f *to, const Math::Vector4f *min,
                       const Math::Vector4f *max, Math::Vector4f *hitOut,
                       Math::Vector4f *normalOut); // 0x004EB570
Math::Vector4f ProjectOnLine(const Math::Vector4f *a, const Math::Vector4f *b,
                             const Math::Vector4f *p); // 0x004EE610
int SegmentSphereIntersections(const Math::Vector4f *center, float radius, const Math::Vector4f *start,
                               const Math::Vector4f *end, Math::Vector4f *out1, Math::Vector4f *out2,
                               int flag); // 0x004EE730
int SegmentIntersectsPolygon(const Math::Vector4f *verts, int count, const Math::Vector4f *a, const Math::Vector4f *b,
                             Math::Vector4f *outPoint,
                             Math::Vector4f *outNormal); // 0x004EE9B0
// Its result and static direction are 16-aligned vectors (early-out copies x, y, z; static built (0, 0, 0)).
Math::Vector4f *NearestPointOnSegment(Math::Vector4f *out, const Math::Vector4f *a, const Math::Vector4f *b,
                                      const Math::Vector4f *p); // 0x004EED50
bool SegmentIntersection2D(const float *p0, const float *p1, const float *q0, const float *q1,
                           float *out); // 0x0074BBC0
} // namespace Geometry

// Free functions defined in Geometry.cpp, declared here once for all users.
namespace Math
{
class Vector4f;
} // namespace Math

namespace Geometry
{
bool SegmentMeetsCircle(const ::Math::Vector4f *, const ::Math::Vector4f *, const ::Math::Vector4f *, float);
} // namespace Geometry

namespace Geometry
{
bool PointInTriangle(::Math::Vector4f *, ::Math::Vector4f *, ::Math::Vector4f *, ::Math::Vector4f *);
} // namespace Geometry

namespace Geometry
{
int WithinRadius2D(const ::Math::Vector4f *, float, const ::Math::Vector4f *, float);
} // namespace Geometry
