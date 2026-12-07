#pragma once

// Free functions defined in GeometryQueries.cpp, declared here once for all users.
namespace Math
{
class Vector4f;
} // namespace Math

namespace Geometry
{
int SegmentIntersectsPolygon(const ::Math::Vector4f *, int, const ::Math::Vector4f *, const ::Math::Vector4f *, ::Math::Vector4f *, ::Math::Vector4f *);
} // namespace Geometry
