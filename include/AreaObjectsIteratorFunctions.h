#pragma once

// Free functions defined in AreaObjectsIterator.cpp, declared here once for all users.
class CCObject;
namespace Math
{
class Vector4f;
} // namespace Math

unsigned char IsObjectOnScreen(::CCObject *, const ::Math::Vector4f *, int, int);
