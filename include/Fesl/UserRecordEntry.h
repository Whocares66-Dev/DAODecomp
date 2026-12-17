#pragma once

#include "Fesl/UserInfoImpl.h"
#include "Fesl/UserKeySet.h"

namespace Fesl
{
// The value constructed by 0x00443C30 in the 0x100-byte node payload.
// 0x00443450 constructs the user member first and the inline set at +0xE0.
struct UserRecordEntry
{
    UserRecordEntry(); // 0x00443450
    UserInfoImpl user;
    UserKeySet keys;
};
} // namespace Fesl
