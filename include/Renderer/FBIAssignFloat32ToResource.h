#pragma once
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBFloat32Resource.h"

namespace Renderer
{
class FBIAssignFloat32ToResource : public FrameBufferInstruction
{
  public:
    FBIAssignFloat32ToResource(FBFloat32Resource *resource, float value);
    virtual void Execute();
    FBFloat32Resource *target;
    float value;
};
} // namespace Renderer
