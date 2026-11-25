#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x005502C0
template<>
GraphicsStructures::PhysicsSpriteParticle& GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::operator[](unsigned int index)
{
    return data[index];
}