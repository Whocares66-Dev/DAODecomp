#pragma once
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
class FrameBufferInstruction {
public:
    FrameBufferInstruction() : enabled(0), unk8(2) {}
    virtual ~FrameBufferInstruction();
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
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
