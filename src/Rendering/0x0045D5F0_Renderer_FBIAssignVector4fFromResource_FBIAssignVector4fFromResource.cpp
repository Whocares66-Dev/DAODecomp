namespace std {
struct wstring {
    char pad[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src);
};
}

namespace Renderer {

class FrameBufferFilter {
public:
    float* GetVector4Parameter(void* name);
    float* SetVector4Parameter(void* name, float* initial);
};

class FrameBufferInstruction {
public:
    FrameBufferInstruction() {
        enabled = 0;
        unk8 = 4;
    }
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char enabled;
    unsigned char pad5;
    unsigned short pad6;
    int unk8;
};

class FBIAssignVector4fFromResource : public FrameBufferInstruction {
public:
    FBIAssignVector4fFromResource(void* resource, void* filter, wchar_t* param);
    virtual void Execute();
    Math::VectorUA4f* dest;
    char* srcBase;
};

}

// FUNCTION: 0x0045D5F0
Renderer::FBIAssignVector4fFromResource::FBIAssignVector4fFromResource(void* resource, void* filter, wchar_t* param)
{
    if (filter != 0 && resource != 0 && param != 0) {
        std::wstring name(param);
        this->srcBase = (char*)resource;
        Renderer::FrameBufferFilter* f = (Renderer::FrameBufferFilter*)filter;
        this->dest = (Math::VectorUA4f*)f->GetVector4Parameter(&name);
        if (this->dest == 0) {
            float* init = (float*)(this->srcBase + 0x2c);
            this->dest = (Math::VectorUA4f*)f->SetVector4Parameter(&name, init);
        }
        if (this->dest != 0) {
            this->enabled = 1;
        }
    }
}
