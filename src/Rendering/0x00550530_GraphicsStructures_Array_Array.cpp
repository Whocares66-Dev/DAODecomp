#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "GraphicsStructures/Array.h"


// FUNCTION: 0x00550530
template<>
GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::~Array()
{
    delete[] data;
}
