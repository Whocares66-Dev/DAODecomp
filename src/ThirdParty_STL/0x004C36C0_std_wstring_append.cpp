#include <string.h>
#pragma intrinsic(wcslen)

namespace std {
class wstring {
public:
    int pad0[7];
    void* append(const wchar_t* ptr, unsigned int count);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int unk1C;
    static const wchar_t s_emptyChars[];
    ECString* append(const wchar_t* value);
};
}

// FUNCTION: 0x004C36C0
ECBase::ECString* ECBase::ECString::append(const wchar_t* value)
{
    if (value == 0) {
        value = s_emptyChars;
    }
    text.append(value, wcslen(value));
    return this;
}
