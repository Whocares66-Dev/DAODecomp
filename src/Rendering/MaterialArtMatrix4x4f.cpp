#include "../../include/Graphics/MaterialArtMatrix4x4f.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}


// SAMEUNIT: the exe keeps `this` in edx across the call to MaterialArtParameter's constructor 0x0050F250, so its
// body is visible here: the original compiled 0x0050F070..0x0050F670 (MaterialArtParameter, Float, Matrix4x4f,
// Texture, Vector4f) as one unit. Until those files are regrouped, this copy keeps it in the unit.
__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter() : unk4(false), nameId(0), valid(true) {}

namespace std {
template<class C> struct char_traits {};
}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    wstring();
    ~wstring();
};
}

namespace std {
struct ios_base {
    int pad[0x22];
    ~ios_base();
};
}

namespace std {
template<class C, class T>
class basic_istream : public ios_base {
public:
    basic_istream& operator>>(float& value);
};
}

class WideStringStream : public std::basic_istream<wchar_t, std::char_traits<wchar_t> > {
public:
    WideStringStream();
    void* ResetWideStringStream(std::wstring s);
};

// From src/Rendering/0x0050F230_Graphics_MaterialArtMatrix4x4f_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F230
void Graphics::MaterialArtMatrix4x4f::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x60;
}

// From src/Rendering/0x0050F290_Graphics_MaterialArtMatrix4x4f_MaterialArtMatrix4x4f.cpp
// FUNCTION: 0x0050F290
Graphics::MaterialArtMatrix4x4f::MaterialArtMatrix4x4f()
    : Graphics::MaterialArtParameter()
{
}

// From src/Rendering/0x0050F2D0_Graphics_MaterialArtMatrix4x4f_Validate.cpp
// FUNCTION: 0x0050F2D0
bool Graphics::MaterialArtMatrix4x4f::Validate()
{
    bool result = MaterialArtParameter::Validate();
    valid = result;
    return result;
}

// From src/Rendering/0x0050F670_Graphics_MaterialArtMatrix4x4f_SetDefault.cpp
// FUNCTION: 0x0050F670
void Graphics::MaterialArtMatrix4x4f::SetDefault(void* text)
{
    WideStringStream ss;
    if (*(int*)((char*)text + 0x14) != 0) {
        ss.ResetWideStringStream(*(std::wstring*)text);
        ss >> *(float*)((char*)this + 0x10);
        ss >> *(float*)((char*)this + 0x14);
        ss >> *(float*)((char*)this + 0x18);
        ss >> *(float*)((char*)this + 0x1c);
        ss >> *(float*)((char*)this + 0x20);
        ss >> *(float*)((char*)this + 0x24);
        ss >> *(float*)((char*)this + 0x28);
        ss >> *(float*)((char*)this + 0x2c);
        ss >> *(float*)((char*)this + 0x30);
        ss >> *(float*)((char*)this + 0x34);
        ss >> *(float*)((char*)this + 0x38);
        ss >> *(float*)((char*)this + 0x3c);
        ss >> *(float*)((char*)this + 0x40);
        ss >> *(float*)((char*)this + 0x44);
        ss >> *(float*)((char*)this + 0x48);
        ss >> *(float*)((char*)this + 0x4c);
        this->unk4 = true;
    }
}
