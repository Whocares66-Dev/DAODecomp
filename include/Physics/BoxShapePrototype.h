#pragma once
#include "Physics/ShapePrototype.h"
#include <xmmintrin.h>

namespace Physics
{
class BoxShapePrototype : public ShapePrototype
{
  public:
    BoxShapePrototype(float *src);
    BoxShapePrototype();
    virtual ~BoxShapePrototype()
    {
    }
    virtual void GetMemoryFootprint(int *size, int *extra);
    virtual BoxShapePrototype *Clone();
    union {
        struct
        {
            float unkE0, unkE4, unkE8, unkEC;
        };
        __m128 vec0E0;
    };
};
} // namespace Physics
