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
    EmitterRenderObj *first;      // +0x0
    int unk4;                     // +0x4 own, 1 files
    EmitterRenderObj *second;     // +0x8 own, 1 files
    Array<Splat> splats;          // +0xC own, 1 files
};
} // namespace GraphicsStructures
