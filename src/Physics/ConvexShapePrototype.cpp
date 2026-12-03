#include "Physics/ConvexShapePrototype.h"

namespace ECMemory
{
}

namespace Physics
{
class ConvexShapeData
{
  public:
    virtual void Release(int freeMemory);
};
} // namespace Physics

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

// FUNCTION: 0x0081B600
Physics::ConvexShapePrototype::ConvexShapePrototype()
    : Physics::ShapePrototype(4, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    field_0xE0 = 0;
    field_0xE4 = 0;
    field_0xE8 = 0;
    field_0xEC = 0;
    field_0xF0 = 0;
    field_0xF4 = 0;
    field_0xF8 = 0;
    field_0xFC = 0;
    field_0x100 = 0;
}
