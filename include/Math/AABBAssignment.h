#pragma once
#include "Math/AABB.h"

inline Math::CollisionObject &Math::CollisionObject::operator=(const CollisionObject &source)
{
    matrices[0] = source.matrices[0];
    matrices[1] = source.matrices[1];
    matrices[2] = source.matrices[2];
    matrices[3] = source.matrices[3];
    return *this;
}

inline Math::AABB &Math::AABB::operator=(const AABB &source)
{
    CollisionObject::operator=(source);
    min.v = source.min.v;
    max.v = source.max.v;
    center.v = source.center.v;
    return *this;
}
