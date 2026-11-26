#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x00552180
template<>
void GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::SetSize(unsigned int n)
{
    if (n == 0) {
        if (data != 0) {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity) {
        SetCapacity(n);
    }
    size = n;
}