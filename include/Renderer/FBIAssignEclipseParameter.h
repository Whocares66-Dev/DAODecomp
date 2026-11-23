#pragma once
#include "Renderer/FrameBufferInstruction.h"
#include <windows.h>
#include "VC8StringFwd.h"
namespace Renderer {
struct EclipseSource {
    int pad0[10];
    unsigned char ready;
    char pad1[3];
    int pad2;
    float value;
};

class FrameBufferFilter {
public:
    float* GetFloatParameter(VC8WideString* name);
    float* SetFloatParameter(VC8WideString* name, float initial);
};
class FBIAssignEclipseParameter : public FrameBufferInstruction {
public:
    FBIAssignEclipseParameter(EclipseSource* resource, FrameBufferFilter* filter, wchar_t* param);
    virtual void Execute();
    float* target;
    EclipseSource* source;
};
}
