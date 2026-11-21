#pragma once

namespace Renderer {
class FrameBufferFilter {
public:
    float* GetFloatParameter(void* name);
    float* SetFloatParameter(void* name, float initial);
};
}

namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() { enabled = 0; unk8 = 0; }
    virtual ~FrameBufferInstruction();
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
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

