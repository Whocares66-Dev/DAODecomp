#pragma once

#include "Fesl/FeslDateTime.h"
#include <stddef.h>

namespace Fesl
{

class FeslUnknown_0041F960;

// Theater/messenger connection settings read from a login response by the constructor 0x004227E0 (built on the
// stack by 0x0042C050): ports, addresses, address remapping, activity timeout and the server's current time.
struct FeslUnknown_004227E0
{
    explicit FeslUnknown_004227E0(FeslUnknown_0041F960 *fields); // 0x004227E0

    FeslUnknown_0041F960 *owner; // +0x000
    char theaterIp[64];          // +0x004
    char messengerIp[64];        // +0x044
    char addressRemapping[1024]; // +0x084
    int theaterPort;             // +0x484
    int messengerPort;           // +0x488
    int timeout;                 // +0x48C
    FeslDateTime currentTime;    // +0x490
};

typedef char FeslUnknown_004227E0_off_currentTime[offsetof(FeslUnknown_004227E0, currentTime) == 0x490 ? 1 : -1];
typedef char FeslUnknown_004227E0_size[sizeof(FeslUnknown_004227E0) == 0x49C ? 1 : -1];

} // namespace Fesl
