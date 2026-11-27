#pragma once
#include "Renderer/FrameBufferInstruction.h"
#include <windows.h>
namespace Renderer {
struct EclipseSource {
  int pad0[10];
  unsigned char ready;
  char pad1[3];
  int pad2;
  float value;
};

class FrameBufferFilter;
class FBIAssignEclipseParameter : public FrameBufferInstruction {
public:
  FBIAssignEclipseParameter(EclipseSource *resource, FrameBufferFilter *filter,
                            wchar_t *param);
  virtual void Execute();
  float *target;
  EclipseSource *source;
};
} // namespace Renderer
