#include "VC8StringOperations.h"
#include "Renderer/IFBGenericSurfaceResource.h"

namespace D3DDriver
{
class D3DGraphicsDriverManager;
}

namespace Renderer
{
class TripleSource
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual Triple *GetTriple(Triple *out);
};
} // namespace Renderer

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    static D3DGraphicsDriverManager *Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual Renderer::TripleSource *GetCurrent();
};
} // namespace D3DDriver

wchar_t *__cdecl wcsncpy(wchar_t *dst, const wchar_t *src, size_t count);

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

wchar_t *__cdecl wcstok(wchar_t *string, const wchar_t *delimiters);

int __cdecl _wtoi(const wchar_t *string);

__forceinline unsigned length(const wchar_t *s)
{
    const wchar_t *p = s;
    const wchar_t *q = p + 1;
    wchar_t c;
    do
    {
        c = *p++;
    } while (c);
    return p - q;
}

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

#include <stddef.h>
namespace
{
typedef Renderer::IFBGenericSurfaceResource StdLayoutClass0;
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char StdOffset0_unk30[offsetof(StdLayoutClass0, unk30) == 0x30 ? 1 : -1];
typedef char StdOffset0_unk34[offsetof(StdLayoutClass0, unk34) == 0x34 ? 1 : -1];
typedef char StdOffset0_unk38[offsetof(StdLayoutClass0, unk38) == 0x38 ? 1 : -1];
typedef char StdOffset0_unk3C[offsetof(StdLayoutClass0, unk3C) == 0x3C ? 1 : -1];
typedef char StdOffset0_cur[offsetof(StdLayoutClass0, cur) == 0x40 ? 1 : -1];
} // namespace

// From
// src/Rendering/0x00455860_Renderer_IFBGenericSurfaceResource_IFBGenericSurfaceResource.cpp
// FUNCTION: 0x00455860
Renderer::IFBGenericSurfaceResource::IFBGenericSurfaceResource(const ECBase::ECString &name, int kind)
    : FrameBufferResource(name, kind)
{
    unk34 = -1.0f;
    unk38 = -1.0f;
    ReadBackBufferSize();
}

// From
// src/Rendering/0x004558E0_Renderer_IFBGenericSurfaceResource_SetFormat.cpp
// FUNCTION: 0x004558E0
void Renderer::IFBGenericSurfaceResource::SetFormat(int format)
{
    unk3C = format;
}

// From
// src/Rendering/0x0045D9D0_Renderer_IFBGenericSurfaceResource_ReadBackBufferSize.cpp
// FUNCTION: 0x0045D9D0
void Renderer::IFBGenericSurfaceResource::ReadBackBufferSize()
{
    Triple buf;
    D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
    Renderer::TripleSource *s = m->GetCurrent();
    Triple *t = s->GetTriple(&buf);
    cur = *t;
    unk2C = cur.a;
    unk30 = cur.b;
    unk3C = 3;
}

// From
// src/Rendering/0x0045DA20_Renderer_IFBGenericSurfaceResource_ParseSize.cpp
// FUNCTION: 0x0045DA20
int Renderer::IFBGenericSurfaceResource::ParseSize(const wchar_t *text, float *scale)
{
    static wchar_t s_buffer[128];
    static const wchar_t *s_sizeSeparators = L" \t/+*-";
    *scale = -1.0f;
    unsigned len = wcslen(text);
    if (len < 0xb)
    {
        return _wtoi(text);
    }
    unsigned count = len;
    if (len >= 0x7f)
    {
        count = 0x7f;
    }
    wcsncpy(s_buffer, text, count);
    const wchar_t *delimiters = s_sizeSeparators;
    int result = 0;
    s_buffer[count] = 0;
    wchar_t *tok = wcstok(s_buffer, delimiters);
    if (_wcsicmp(tok, L"backbuffer_width") == 0)
    {
        result = unk40;
        *scale = 1.0f;
    }
    else if (_wcsicmp(tok, L"backbuffer_height") == 0)
    {
        result = unk44;
        *scale = 1.0f;
    }
    if (len > wcslen(tok))
    {
        wcschr(text, L'+');
        wcschr(text, L'-');
        const wchar_t *star = wcschr(text, L'*');
        if (star != 0)
        {
            int v = _wtoi(text + (star - text) + 1);
            float f = (float)(unsigned)v;
            *scale = f;
            return v * result;
        }
        const wchar_t *slash = wcschr(text, L'/');
        if (slash != 0)
        {
            int v = _wtoi(text + (slash - text) + 1);
            if (v != 0)
            {
                float f = (float)(unsigned)v;
                float inv = 1.0f / f;
                *scale = inv;
                float r = (float)(unsigned)result;
                return (unsigned int)(r * inv);
            }
        }
    }
    return result;
}

// From
// src/Rendering/0x0045DBF0_Renderer_IFBGenericSurfaceResource_SetAttribute.cpp
// FUNCTION: 0x0045DBF0
void Renderer::IFBGenericSurfaceResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (_wcsicmp(name, L"width") == 0)
    {
        unk2C = ParseSize(value, &unk34);
    }
    else if (_wcsicmp(name, L"height") == 0)
    {
        unk30 = ParseSize(value, &unk38);
    }
    else if (_wcsicmp(name, L"format") == 0)
    {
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
