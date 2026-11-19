// Candidate for 0x0045E080 Renderer::FBBackbufferResource::SetAttribute.

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);
int __cdecl _wtoi(const wchar_t *str);

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    void* name[7];
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
};

class FBBackbufferResource : public FrameBufferResource {
public:
    FBBackbufferResource(void* name, int sizeClass);
    virtual void SetAttribute();
    virtual void IsValid();
    void SetAttribute(wchar_t* name, wchar_t* value);
    int sizeClass;
};
}

// FUNCTION: 0x0045E080
void Renderer::FBBackbufferResource::SetAttribute(wchar_t* name, wchar_t* value)
{
    if (_wcsicmp(name, L"index") == 0) {
        this->sizeClass = _wtoi(value);
        this->dirty = 1;
    }
}
