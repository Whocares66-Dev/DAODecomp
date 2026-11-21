#pragma once
#include <windows.h>
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring(const wchar_t* s);
    ~wstring();
};
}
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
    float* GetFloatParameter(std::wstring* name);
    float* SetFloatParameter(std::wstring* name, float initial);
};
class FBIAssignEclipseParameter : public FrameBufferInstruction {
public:
    FBIAssignEclipseParameter(EclipseSource* resource, FrameBufferFilter* filter, wchar_t* param);
    virtual void Execute();
    float* target;
    EclipseSource* source;
};
}
