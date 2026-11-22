#include "ECBase/ECString.h"

class String : public ECBase::ECString {
public:
    std::wstring& FUN_004C1930(const wchar_t* value, unsigned count);
    ECBase::ECString* FUN_004C36C0(const wchar_t* value);
};

// FUNCTION: 0x004C36C0
ECBase::ECString* String::FUN_004C36C0(const wchar_t* value)
{
    if (value == 0) {
        value = s_emptyChars;
    }
    FUN_004C1930(value, (unsigned)wcslen(value));
    return this;
}
