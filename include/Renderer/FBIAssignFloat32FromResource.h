#pragma once

#pragma push_macro("FBFloat32Resource")
#pragma push_macro("FrameBufferInstruction")
#undef FBFloat32Resource
#undef FrameBufferInstruction
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FrameBufferFilter;
class FBIAssignFloat32FromResource : public FrameBufferInstruction
{
  public:
    unsigned char EnabledFlag() const
    {
        return enabled;
    }
    void SetEnabledFlag(unsigned char value)
    {
        enabled = value;
    }
    __declspec(property(get = EnabledFlag, put = SetEnabledFlag)) unsigned char field4;
    float *target;             // +0xC
    FBFloat32Resource *source; // +0x10
    FBIAssignFloat32FromResource(FBFloat32Resource *resource, FrameBufferFilter *filter, const wchar_t *param);
    virtual void Execute();
};
} // namespace Renderer

#pragma pop_macro("FrameBufferInstruction")
#pragma pop_macro("FBFloat32Resource")
