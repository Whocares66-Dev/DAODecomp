#include <windows.h>

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace std {
class ios_base {
public:
    ~ios_base();
    bool FUN_004D29D0();
};
template<class C> struct char_traits {};
template<class C> struct allocator {};
template<class C, class T> class basic_istream {
public:
    void operator>>(float& v);
};
template<class C, class T, class A> class basic_stringstream {
public:
    basic_stringstream();
    ~basic_stringstream();
    int pad[0x88 / 4];
};
}

namespace Core {
class Core {
public:
    void WideIostreamClearAndWrite(const wchar_t* value);
};
}

namespace Renderer {
class IFBGenericSurfaceResource {
public:
    void SetAttribute(const wchar_t* name, const wchar_t* value);
};

class FBRenderTargetResource {
public:
    void SetAttribute(const wchar_t* name, const wchar_t* value);
    void ApplyProperties(const wchar_t* name);
    int pad0[0x4C / 4];
    unsigned unk4C;
    int unk50;
    int pad1[(0x60 - 0x54) / 4];
    float unk60[4];
    float unk70;
    unsigned char unk74;
};
}

// FUNCTION: 0x00461640
void Renderer::FBRenderTargetResource::SetAttribute(const wchar_t* name, const wchar_t* value)
{
    ((Renderer::IFBGenericSurfaceResource*)this)->SetAttribute(name, value);
    if (_wcsicmp(name, L"format") == 0) {
        unk4C |= 1;
    }
    else if (_wcsicmp(name, L"depth") == 0) {
        int fmt = 0x1c;
        if (_wcsicmp(value, L"d24x8") == 0) {
            fmt = 0x1d;
        }
        unk50 = fmt;
        if (_wcsicmp(value, L"backbuffer") == 0) {
            unk4C |= 4;
        }
        else {
            unk4C |= 2;
        }
    }
    else if (_wcsicmp(name, L"width") == 0) {
        if (_wcsicmp(value, L"backbuffer_width") == 0) {
            unk4C |= 0x20;
        }
    }
    else if (_wcsicmp(name, L"height") == 0) {
        if (_wcsicmp(value, L"backbuffer_height") == 0) {
            unk4C |= 0x40;
        }
    }
    else {
        if (_wcsicmp(name, L"shared") == 0) {
            if (_wcsicmp(value, L"true") == 0) {
                unk4C |= 0x10;
                return;
            }
        }
        if (_wcsicmp(name, L"properties") == 0) {
            ApplyProperties(value);
        }
        else if (_wcsicmp(name, L"autoclear") == 0) {
            unk4C |= 0x80;
            std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > ss;
            ((Core::Core*)&ss)->WideIostreamClearAndWrite(value);
            float* p = unk60;
            if (!((std::ios_base*)&ss)->FUN_004D29D0()) {
                do {
                    if (p > (float*)((char*)this + 0x6C)) break;
                    ((std::basic_istream<wchar_t, std::char_traits<wchar_t> >*)&ss)->operator>>(*p);
                    p = p + 1;
                } while (!((std::ios_base*)&ss)->FUN_004D29D0());
            }
        }
    }
}
