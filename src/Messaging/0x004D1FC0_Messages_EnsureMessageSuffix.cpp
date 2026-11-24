#include "ECBase/ECString.h"

namespace Messages {
// FUNCTION: 0x004D1FC0
ECBase::ECString EnsureMessageSuffix(const ECBase::ECString& name)
{
    ECBase::ECString result(name);
    if (result.Right(7) != L"Message") {
        result.append(L"Message");
    }
    return result;
}
}
