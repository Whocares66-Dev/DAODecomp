#include <wchar.h>

namespace std {
struct wstring {
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    char data[0x1c];
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Renderer {
class FrameBufferResource {
public:
    virtual void SetAttribute(wchar_t* name, wchar_t* value) = 0;
    virtual void IsValid() = 0;
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();

    int kind;
    int exposeMode;
    std::wstring name;
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
};
}

namespace Renderer {
class IFBGenericSurfaceResource : public FrameBufferResource {
public:
    virtual void SetFormat(int format);
    virtual void SetAttribute(wchar_t* name, wchar_t* value);
    int ParseSize(wchar_t* text, float* out);

    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    int unk3C;
};
}

// FUNCTION: 0x0045DBF0
void Renderer::IFBGenericSurfaceResource::SetAttribute(wchar_t* name, wchar_t* value)
{
    if (_wcsicmp(name, L"width") == 0) {
        unk2C = ParseSize(value, &unk34);
    } else if (_wcsicmp(name, L"height") == 0) {
        unk30 = ParseSize(value, &unk38);
    } else if (_wcsicmp(name, L"format") == 0) {
        int fmt = 3;
        if (_wcsicmp(value, L"a16b16g16r16") == 0)
            fmt = 0xb;
        if (_wcsicmp(value, L"a16b16g16r16f") == 0)
            fmt = 0x21;
        else if (_wcsicmp(value, L"a32b32g32r32f") == 0)
            fmt = 0x24;
        else if (_wcsicmp(value, L"g16r16") == 0)
            fmt = 9;
        else if (_wcsicmp(value, L"g16r16f") == 0)
            fmt = 0x20;
        else if (_wcsicmp(value, L"g32r32f") == 0)
            fmt = 0x23;
        else if (_wcsicmp(value, L"r32f") == 0)
            fmt = 0x22;
        else if (_wcsicmp(value, L"r8g8b8") == 0)
            fmt = 2;
        else if (_wcsicmp(value, L"l8") == 0)
            fmt = 0xc;
        unk3C = fmt;
    }
}
