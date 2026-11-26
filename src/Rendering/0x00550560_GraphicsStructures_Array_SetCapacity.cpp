#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x00550560
template<>
void GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::SetCapacity(unsigned int n)
{
    PhysicsSpriteParticle* old = data;
    capacity = n;
    data = new PhysicsSpriteParticle[n];
    for (unsigned int i = 0; i < size; ++i) {
        data[i].CopyActorFrom(&old[i]);
    }
    if (old != 0) {
        delete[] old;
    }
}