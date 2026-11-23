#include "../../include/Graphics/MaterialArtVector4f.h"
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}

namespace std {
struct ios_base {
    ~ios_base();
};
}

namespace std {
template<class T>
struct char_traits {};
}

namespace std {
template<class C, class T>
struct basic_istream : ios_base {
    basic_istream& operator>>(float& value);
};
}

namespace std {
struct basic_stringstream : basic_istream<wchar_t, char_traits<wchar_t> > {
    int pad[0x22];
    basic_stringstream();
    char FUN_004D29D0();
    void* ResetWideStringStream(wstring s);
};
}

// From src/Rendering/0x0050F0B0_Graphics_MaterialArtVector4f_GetType.cpp
// FUNCTION: 0x0050F0B0
int Graphics::MaterialArtVector4f::GetType()
{
    return (1 < unk10) + 2;
}

// From src/Rendering/0x0050F210_Graphics_MaterialArtVector4f_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F210
void Graphics::MaterialArtVector4f::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x28;
}

// From src/Rendering/0x0050F420_Graphics_MaterialArtVector4f_MaterialArtVector4f.cpp
// FUNCTION: 0x0050F420
Graphics::MaterialArtVector4f::~MaterialArtVector4f()
{
}

// From src/Rendering/0x0050F4E0_Graphics_MaterialArtVector4f_MaterialArtVector4f.cpp
// FUNCTION: 0x0050F4E0
Graphics::MaterialArtVector4f::MaterialArtVector4f()
    : MaterialArtParameter(), items(0)
{
    flag24 = 0;
}

// From src/Rendering/0x0050F540_Graphics_MaterialArtVector4f_SetDefault.cpp
// FUNCTION: 0x0050F540
void Graphics::MaterialArtVector4f::SetDefault(void* text)
{
    this->flag4 = 1;
    std::basic_stringstream ss;
    this->items.Clear(false);
    if (((std::wstring*)text)->pad[5] != 0) {
        ss.ResetWideStringStream(*(std::wstring*)text);
        while (ss.FUN_004D29D0() != 1) {
            Math::VectorUA4f v(0.0f, 0.0f, 0.0f, 0.0f);
            ss >> v.x;
            ss >> v.y;
            ss >> v.z;
            ss >> v.w;
            this->items.push_back(&v);
        }
    }
}

// From src/Rendering/0x00920030_Graphics_MaterialArtVector4f_GetValuePointer.cpp
#define unk14 items.pad[0]
// FUNCTION: 0x00920030
int* Graphics::MaterialArtVector4f::GetValuePointer()
{
    return &unk14;
}

#undef unk14

