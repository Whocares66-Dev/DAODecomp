#pragma once

namespace Fesl
{

struct UserIdLookup
{
    const char *nameSpace; // +0x00
    __int64 userId;        // +0x08
};

struct UserNameLookup
{
    const char *nameSpace; // +0x00
    const char *userName;  // +0x04
};

} // namespace Fesl
