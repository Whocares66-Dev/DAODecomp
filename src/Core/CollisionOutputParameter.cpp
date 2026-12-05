#include "PCH/CorePCH.h"
#include "Math/CollisionOutputParameter.h"
#include <new>

// From src/Core/0x00538140_Math_CollisionOutputParameter_operator.cpp
// FUNCTION: 0x0069F740 Math::CollisionOutputParameter::~CollisionOutputParameter
#pragma inline_depth(0)
void dao_emit_CollisionOutputParameter_dtor(Math::CollisionOutputParameter *p)
{
    p->Math::CollisionOutputParameter::~CollisionOutputParameter();
}
#pragma inline_depth()

Math::CollisionOutputParameter *dao_emit_CollisionOutputParameter_ctor(void *mem, void *src)
{
    return ::new (mem) Math::CollisionOutputParameter(src);
}
