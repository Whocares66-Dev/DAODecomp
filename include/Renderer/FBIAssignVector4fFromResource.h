#pragma once
#include "Renderer/FrameBufferInstruction.h"

#include "Math/VectorUA4f.h"
#include "Renderer/FBVector4fResource.h"

namespace Renderer
{
class FrameBufferFilter;
class FBIAssignVector4fFromResource : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D6D0
    FBIAssignVector4fFromResource(FBVector4fResource *resource, FrameBufferFilter *filter, wchar_t *param);
    Math::VectorUA4f *dest; // +0xC
    FBVector4fResource *source; // +0x10
};
} // namespace Renderer
