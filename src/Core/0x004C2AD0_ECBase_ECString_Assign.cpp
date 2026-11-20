#include <string.h>
#pragma intrinsic(wcslen)

namespace std {
class wstring {
public:
    int pad0[7];
    void* assign(const wchar_t* ptr, unsigned int count);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int unk1C;
    static const wchar_t s_emptyChars[];
    ECString* Assign(const wchar_t* value);
};
}

// FUNCTION: 0x004C2AD0
ECBase::ECString* ECBase::ECString::Assign(const wchar_t* value)
{
    if (value == 0) {
        value = s_emptyChars;
    }
    text.assign(value, wcslen(value));
    return this;
}
