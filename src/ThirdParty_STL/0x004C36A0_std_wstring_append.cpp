#include "ECBase/ECString.h"

class String : public ECBase::ECString {
public:
    std::wstring& FUN_004C1820(const std::wstring& right, unsigned offset, unsigned count);
    std::wstring& FUN_004C36A0(const std::wstring& right);
};

// FUNCTION: 0x004C36A0
std::wstring& String::FUN_004C36A0(const std::wstring& right)
{
    FUN_004C1820(right, 0, ~0u);
    return *this;
}
