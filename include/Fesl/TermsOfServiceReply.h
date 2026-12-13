#pragma once

namespace Fesl
{
class TxnPacket;

// Packet and version in the terms of service replies at 0x00434530 and 0x00478AE0.
struct TermsOfServiceReply
{
    TxnPacket *packet; // +0x00
    char version[32];  // +0x04
};
} // namespace Fesl
