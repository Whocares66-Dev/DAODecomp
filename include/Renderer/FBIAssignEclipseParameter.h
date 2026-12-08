#pragma once
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBEclipseResource.h"
#include <windows.h>
namespace Renderer
{

class FrameBufferFilter;
class FBIAssignEclipseParameter : public FrameBufferInstruction
{
  public:
    FBIAssignEclipseParameter(FBEclipseResource *resource, FrameBufferFilter *filter, wchar_t *param);
    virtual void Execute();
    float *target;
    FBEclipseResource *source;
};
} // namespace Renderer
