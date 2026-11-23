#include "ECBase/ECString.h"

namespace MessageDetail {
struct String : ECBase::ECString {
    bool FUN_004C0E80(const wchar_t*);
    ECBase::ECString* FUN_004C36C0(const wchar_t*);
};
}

#pragma strict_gs_check(on)
namespace Messages {
// FUNCTION: 0x004D1FC0
ECBase::ECString EnsureMessageSuffix(const ECBase::ECString& name)
{
    ECBase::ECString result(name);
    if (((MessageDetail::String&)result.Right(7)).FUN_004C0E80(L"Message")) {
        ((MessageDetail::String&)result).FUN_004C36C0(L"Message");
    }
    return result;
}
}
