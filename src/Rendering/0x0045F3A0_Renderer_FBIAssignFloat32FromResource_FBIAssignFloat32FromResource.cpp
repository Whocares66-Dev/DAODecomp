namespace std {
class wstring {
public:
    int pad[5];
    wchar_t buf[4];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Renderer {
class FrameBufferFilter {
public:
    float* GetFloatParameter(void* name);
    float* SetFloatParameter(void* name, float initial);
};

class FBFloat32Resource {
public:
    float GetValue();
};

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

// FUNCTION: 0x0045F3A0
Renderer::FBIAssignFloat32FromResource::FBIAssignFloat32FromResource(void* resource, void* filter, const wchar_t* param)
{
    if (filter != 0 && resource != 0 && param != 0) {
        std::wstring name(param);
        field10 = (FBFloat32Resource*)resource;
        field0C = ((FrameBufferFilter*)filter)->GetFloatParameter(&name);
        if (field0C == 0) {
            field0C = ((FrameBufferFilter*)filter)->SetFloatParameter(&name, field10->GetValue());
        }
        if (field0C != 0) {
            field4 = 1;
        }
    }
}
