namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl FID_conflict__swscanf(const wchar_t* buffer, const wchar_t* format, ...);

namespace Renderer {
class FrameBufferResource {
public:
    FrameBufferResource(void* name, int kind);
    virtual void SetAttribute() = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;          // +0x4
    int exposeMode;    // +0x8
    int unk0C[7];      // +0xC name (std::wstring stand-in)
    unsigned char dirty;     // +0x28
    unsigned char exposed;   // +0x29
    unsigned char animatable;// +0x2A
};

class FBEclipseResource : public FrameBufferResource {
public:
    FBEclipseResource(void* name);
    virtual void SetAttribute();
    virtual void IsValid();
    virtual void OnEvent();
    void SetAttribute(wchar_t* name, wchar_t* value);
    int engineValue;   // +0x2C
    float value;       // +0x30
    int pad34[2];      // +0x34
    unsigned char held;// +0x3C
};
}

// FUNCTION: 0x0045DF70
void Renderer::FBEclipseResource::SetAttribute(wchar_t* name, wchar_t* value)
{
    if (_wcsicmp(name, L"value") == 0)
    {
        this->engineValue = 4;
        if (_wcsicmp(value, L"backbuffer_width") == 0)
            this->engineValue = 0;
        if (_wcsicmp(value, L"backbuffer_height") == 0)
            this->engineValue = 1;
        if (_wcsicmp(value, L"effect_time") == 0)
            this->engineValue = 2;
        if (_wcsicmp(value, L"scene_focalplane") == 0)
            this->engineValue = 3;
        if (this->engineValue != 4)
        {
            this->dirty = 1;
            return;
        }
        return;
    }
    if (_wcsicmp(name, L"expose") == 0)
    {
        if (_wcsicmp(value, L"true") == 0)
        {
            this->exposed = 1;
            this->exposeMode = 0;
            return;
        }
        this->exposed = 0;
        return;
    }
    if (_wcsicmp(name, L"range") == 0)
    {
        FID_conflict__swscanf(value, L"%f %f", &this->pad34[0], &this->pad34[1]);
    }
}
