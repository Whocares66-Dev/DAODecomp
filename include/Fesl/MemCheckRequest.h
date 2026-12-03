#pragma once

namespace Fesl
{

class TxnPacket;

// The memory-check request read from a response (constructed on the stack by 0x004274A0): reads salt, type and the
// memcheck.[] address/length entries, then stores the salted 8-digit hex text.
struct MemCheckRequest
{
    explicit MemCheckRequest(TxnPacket *fields); // 0x004229A0

    TxnPacket *owner; // +0x000
    char text[512];              // +0x004
    int salt;                    // +0x204
};

} // namespace Fesl
