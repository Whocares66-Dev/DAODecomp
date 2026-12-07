#pragma once

#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Splat.h"

namespace Graphics
{
class Batch;
class MaterialObjectInstance;
}

namespace GraphicsStructures
{
class SplatObjectVertexPool;
class SplatObject
{
  public:
    SplatObject(const ECBase::ECString *, unsigned int, unsigned int, unsigned int, void *);
    Graphics::MaterialObjectInstance *materialInstance;
    Graphics::Batch *drawBatch;
    SplatObjectVertexPool *vertexPool;
    // +0xC, the splats: Array<?>::SetSize 0x00540480 destroys 0x50-byte elements
    // (sizeof Splat); ObjectNodeEmitterSprite< PhysicsSpriteParticle>::Clear
    // 0x00552520 reads each element's +0x40 (Splat::poolSlot) through its
    // operator[] 0x0053DD10
    Array<Splat> arr;
    int colourMultiplier[4];
};
} // namespace GraphicsStructures
