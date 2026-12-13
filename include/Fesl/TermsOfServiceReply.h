#pragma once

#include "Fesl/TxnPacket.h"
#include <string.h>

namespace Fesl
{
// Both 0x00434530 and 0x00478AE0 save the packet immediately before the 32-byte version buffer.
class TermsOfServiceReply
{
    TxnPacket *packet; // +0x00

  public:
    char version[32]; // +0x04

    explicit TermsOfServiceReply(TxnPacket *response) : packet(response)
    {
        if (!response->GetString("version", version, sizeof(version)))
            version[0] = 0;
    }

    int TextLength() const
    {
        return strlen(packet->GetData());
    }

    void ReadText(char *text, int len) const
    {
        packet->GetString("tos", text, len);
    }
};
} // namespace Fesl
