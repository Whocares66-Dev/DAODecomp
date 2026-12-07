#pragma once
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Splat.h"
namespace Graphics { class Batch; }

namespace GraphicsStructures
{
class EmitterRenderObj
{
  public:
    virtual ~EmitterRenderObj();
};
class EmitterRenderData
{
  public:
    ~EmitterRenderData();
    EmitterRenderObj *first;  // +0x0
    Graphics::Batch * unk4;                 // +0x4
    EmitterRenderObj *second; // +0x8
    Array<Splat> splats;      // +0xC
};
} // namespace GraphicsStructures
