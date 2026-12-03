#pragma once
#include "Fesl/LoginCredentials.h"

namespace Fesl
{

// The type-3 activation record (0x4AC bytes) passed to handler 8 (ConnectionState8, key 8), built on the
// stack by 0x00434340 with the constructor 0x00432150.
struct LoginActivation
{
    LoginActivation(const char *a, const char *b, const char *c, char flag); // 0x00432150

    int type;              // +0x000, 3
    LoginCredentials data; // +0x004
};

typedef char LoginActivation_size[sizeof(LoginActivation) == 0x4AC ? 1 : -1];

} // namespace Fesl
