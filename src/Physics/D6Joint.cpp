#include "Physics/D6Joint.h"

void __cdecl operator delete(void *) throw();

// From src/Physics/0x00831FC0_Physics_D6Joint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x00831FC0
D6Joint *D6Joint::ScalarDelete(unsigned char flags)
{
    this->D6Joint::~D6Joint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics
