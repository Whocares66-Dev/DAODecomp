#pragma once
#include "ECBase/ECDynArray.h"

template <> ECBase::ECDynArray<int>::~ECDynArray(); // out of line in the exe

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
    ECBase::ECDynArray<int> list; // +0xC own, 1 files
};
} // namespace GraphicsStructures
