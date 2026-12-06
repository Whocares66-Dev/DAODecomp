#pragma once

#include "Fesl/FeslUnknown_00420B10.h"
#include "Fesl/FeslUnknown_00442250.h"

namespace Fesl
{
// The value constructed by 0x00443C30 in the 0x100-byte node payload.
// 0x00443450 constructs the user member first and the inline set at +0xE0.
struct UserRecordEntry
{
    UserRecordEntry(); // 0x00443450
    UserRecordEntry &operator=(const UserRecordEntry &other)
    {
        user = other.user;
        keys = other.keys;
        return *this;
    }
    UserInfoImpl user;
    UserKeySet keys;
};

typedef char UserKeysOffset[offsetof(UserRecordEntry, keys) == 0xE0 ? 1 : -1];
typedef char UserKeysSize[sizeof(UserRecordEntry) == 0x100 ? 1 : -1];
} // namespace Fesl
