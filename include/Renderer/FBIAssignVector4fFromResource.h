#pragma once
#include "Renderer/FrameBufferInstruction.h"

#include "Math/VectorUA4f.h"

namespace Renderer
{
class FBIAssignVector4fFromResource : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D6D0
    FBIAssignVector4fFromResource(char *resource, void *filter, wchar_t *param);
    Math::VectorUA4f *dest; // +0xC
    char *srcBase;          // +0x10
};
} // namespace Renderer
