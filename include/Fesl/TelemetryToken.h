#pragma once

namespace Fesl
{

class TxnPacket;

// The reply to GetTelemetryToken: the token and the enabled and disabled country lists (TelemetryManagerImpl's
// reply handler 0x004236F0 reads one on the stack).
class TelemetryToken
{
  public:
    explicit TelemetryToken(TxnPacket *fields); // 0x00421D40

    unsigned char token[0x100];
    unsigned char enabled[0x400];
    unsigned char disabled[0x400];
};

} // namespace Fesl
