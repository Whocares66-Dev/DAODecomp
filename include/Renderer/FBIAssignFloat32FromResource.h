#pragma once

namespace Renderer {
class FBFloat32Resource {
public:
    int pad0[10];
    bool dirty;
    float value;
    int pad30[4];
    int pad40;
    float rampCurrent;
    int pad48[3];
    bool rampActive;
    float GetValue();
};

float FBFloat32Resource::GetValue() {
    if (rampActive) return rampCurrent;
    return value;
}

class FrameBufferInstruction {
public:
    unsigned char field4;
    int field8;
    FrameBufferInstruction() : field4(0), field8(1) {}
    virtual ~FrameBufferInstruction();
    virtual void Execute() = 0;
    virtual void Refresh();
};

class FBIAssignFloat32FromResource : public FrameBufferInstruction {
public:
    float* field0C;
    FBFloat32Resource* field10;
    FBIAssignFloat32FromResource(void* resource, void* filter, const wchar_t* param);
    virtual void Execute();
};
}




