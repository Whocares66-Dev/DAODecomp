#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// The memory-check request read from a response (constructed on the stack by 0x004274A0): reads salt, type and the
// memcheck.[] address/length entries, then stores the salted 8-digit hex text.
struct FeslUnknown_004229A0
{
    explicit FeslUnknown_004229A0(FeslUnknown_0041F960 *fields); // 0x004229A0

    FeslUnknown_0041F960 *owner; // +0x000
    char text[512];              // +0x004
    int salt;                    // +0x204
};

} // namespace Fesl
