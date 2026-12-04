#pragma once
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/Splat.h"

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
    int unk4;                 // +0x4
    EmitterRenderObj *second; // +0x8
    Array<Splat> splats;      // +0xC
};
} // namespace GraphicsStructures
