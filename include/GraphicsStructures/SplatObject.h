#pragma once

#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Splat.h"
#include "Math/PointUA4f.h"

namespace ECBase
{
class ECString;
}

namespace Graphics
{
class Batch;
class MaterialObjectInstance;
} // namespace Graphics

namespace GraphicsStructures
{
class SplatObjectVertexPool;
class SplatObject
{
  public:
    SplatObject(const ECBase::ECString &materialName, unsigned int columns, unsigned int rows, unsigned int slots,
                const Math::PointUA4f *colourMultiplier); // 0x00541BD0
    // 0x00540010: destroys the batch, deletes the material instance and the vertex pool
    // (ObjectNodeEmitter::~ObjectNodeEmitter 0x005414E0 calls it on splatObject)
    ~SplatObject();
    Graphics::MaterialObjectInstance *materialInstance;
    Graphics::Batch *drawBatch;
    SplatObjectVertexPool *vertexPool;
    // +0xC, the splats: Array<?>::SetSize 0x00540480 destroys 0x50-byte elements
    // (sizeof Splat); ObjectNodeEmitterSprite< PhysicsSpriteParticle>::Clear
    // 0x00552520 reads each element's +0x40 (Splat::poolSlot) through its
    // operator[] 0x0053DD10
    Array<Splat> arr;
    Math::PointUA4f colourMultiplier; // +0x18
};
} // namespace GraphicsStructures
