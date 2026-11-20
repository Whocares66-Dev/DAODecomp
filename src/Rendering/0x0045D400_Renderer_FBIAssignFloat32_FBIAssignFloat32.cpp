namespace std {
struct wstring {
    wchar_t buf[8];
    int pad[3];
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

class FBIAssignFloat32 : public FrameBufferInstruction {
public:
    FBIAssignFloat32(FrameBufferFilter* filter, const wchar_t* param, float value);
    virtual void Execute();
    float* target;
    float value;
};

}

// FUNCTION: 0x0045D400
Renderer::FBIAssignFloat32::FBIAssignFloat32(Renderer::FrameBufferFilter* filter, const wchar_t* param, float v)
{
    if (filter != 0) {
        std::wstring name(param);
        value = v;
        target = filter->GetFloatParameter(&name);
        if (target == 0) {
            target = filter->SetFloatParameter(&name, value);
        }
        if (target != 0) {
            enabled = 1;
        }
    }
}
