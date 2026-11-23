#pragma once
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer {
class FrameBufferFilter {
public:
    float* GetFloatParameter(void* name);
    float* SetFloatParameter(void* name, float initial);
};
}

namespace Renderer {
class FBIAssignFloat32 : public Renderer::FrameBufferInstruction {
public:
    virtual void Execute();  // override slot 1, matched, 0x0045D4D0
    FBIAssignFloat32(FrameBufferFilter* filter, const wchar_t* param, float value);
    float* target;  // +0xC own, 2 files
    float value;  // +0x10 own, 2 files
};
}

