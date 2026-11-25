#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x00552150
template<>
GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0) {
        SetCapacity(n);
    }
}