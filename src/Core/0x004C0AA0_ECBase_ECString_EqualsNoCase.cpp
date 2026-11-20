#include <string.h>

bool __cdecl WideEqualNoCase(const wchar_t* a, const wchar_t* b, unsigned n);

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    static const wchar_t s_emptyChars[2];
    const wchar_t* c_str() const {
        if (capacity18 >= 8)
            return *(const wchar_t**)&data4;
        return (const wchar_t*)&data4;
    }
    bool EqualsNoCase(const wchar_t* str);
};
}

// FUNCTION: 0x004C0AA0
bool ECBase::ECString::EqualsNoCase(const wchar_t* str)
{
    if (str == 0)
        str = s_emptyChars;
    if (unk14 != wcslen(str))
        return false;
    return WideEqualNoCase(c_str(), str, unk14);
}
