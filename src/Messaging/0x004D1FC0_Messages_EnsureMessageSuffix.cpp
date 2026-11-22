#include "ECBase/ECString.h"

namespace MessageDetail {
struct wstring : std::wstring {
    bool FUN_004C0E80(const wchar_t*);
    std::wstring& FUN_004C36C0(const wchar_t*);
};
}

#pragma strict_gs_check(on)
namespace Messages {
// FUNCTION: 0x004D1FC0
std::wstring EnsureMessageSuffix(const std::wstring& name)
{
    std::wstring result(name);
    if (((MessageDetail::wstring&)((ECBase::ECString&)result).Right(7)).FUN_004C0E80(L"Message")) {
        ((MessageDetail::wstring&)result).FUN_004C36C0(L"Message");
    }
    return result;
}
}
