#include <windows.h>

namespace std {
template<class C> struct char_traits {};

struct wstring {
    int pad[7];
    wstring(const wstring& other);
    wstring();
    ~wstring();
};

struct ios_base {
    int pad[0x22];
    ~ios_base();
};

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

namespace Graphics {
class MaterialArtMatrix4x4f {
public:
    int pad0;
    bool unk4;
    int unk8;
    bool unkC;
    int pad10[0x10];
    void SetDefault(void* text);
};
}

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
