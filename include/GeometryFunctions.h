#pragma once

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
