#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x00550530
template<>
GraphicsStructures::Array<GraphicsStructures::PhysicsSpriteParticle>::~Array()
{
    delete[] data;
}