#pragma once

#pragma push_macro("FBFloat32Resource")
#pragma push_macro("FrameBufferInstruction")
#undef FBFloat32Resource
#undef FrameBufferInstruction
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer {
float FBFloat32Resource::GetValue() {
  if (ramp.active)
    return ramp.current;
  return value;
}

class FBIAssignFloat32FromResource : public FrameBufferInstruction {
public:
  unsigned char EnabledFlag() const { return enabled; }
  void SetEnabledFlag(unsigned char value) { enabled = value; }
  __declspec(property(get = EnabledFlag,
                      put = SetEnabledFlag)) unsigned char field4;
  float *field0C;
  FBFloat32Resource *field10;
  FBIAssignFloat32FromResource(void *resource, void *filter,
                               const wchar_t *param);
  virtual void Execute();
};
} // namespace Renderer

#pragma pop_macro("FrameBufferInstruction")
#pragma pop_macro("FBFloat32Resource")
