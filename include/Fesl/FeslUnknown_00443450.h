#pragma once

#include "Fesl/FeslUnknown_00420B10.h"
#include "Fesl/FeslUnknown_00442250.h"

namespace Fesl
{
// The value constructed by 0x00443C30 in the 0x100-byte node payload.
// 0x00443450 constructs the user member first and the inline set at +0xE0.
struct FeslUnknown_00443450
{
    FeslUnknown_00443450(); // 0x00443450
    FeslUnknown_00420B10 user;
    FeslUnknown_00442250 keys;
};

typedef char UserKeysOffset[offsetof(FeslUnknown_00443450, keys) == 0xE0 ? 1 : -1];
typedef char UserKeysSize[sizeof(FeslUnknown_00443450) == 0x100 ? 1 : -1];
} // namespace Fesl
