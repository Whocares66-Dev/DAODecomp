#pragma once

namespace Fesl
{

// Output record for userInfo entries. 0x004438B0 constructs it before
// passing it to the tag reader at 0x00425C60.
struct FeslUnknown_0041CC90
{
    FeslUnknown_0041CC90(); // 0x0041CC90

    char name[64];
    char nameSpace[16];
    __int64 userId;
    __int64 masterUserId;
    __int64 xuid;
};

} // namespace Fesl
