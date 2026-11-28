#pragma once
#include "GraphicsStructures/VertexPool.h"

namespace GraphicsStructures
{
class ParticleVertexPool : public VertexPool
{
  public:
    ParticleVertexPool(unsigned int stride, unsigned int capacityQuads, unsigned int mostPerAllocation);
    virtual ~ParticleVertexPool();
    virtual void Lock();
    virtual bool Unlock();
    void Reset();
    void *Allocate(unsigned int *quads, unsigned int *baseVertex);
    unsigned int quadsAsked;
    unsigned int sharePercent;
    unsigned int capacityQuads;
    unsigned int mostQuadsPerAllocation;
    unsigned int quadsGranted;
};
} // namespace GraphicsStructures
