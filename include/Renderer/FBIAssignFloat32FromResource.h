#pragma once

#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FrameBufferFilter;
class FBIAssignFloat32FromResource : public FrameBufferInstruction
{
  public:
    float *target;             // +0xC
    FBFloat32Resource *source; // +0x10
    FBIAssignFloat32FromResource(FBFloat32Resource *resource, FrameBufferFilter *filter, const wchar_t *param);
    virtual void Execute();
};
} // namespace Renderer
