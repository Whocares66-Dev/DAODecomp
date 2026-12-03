#pragma once

namespace Fesl
{

class TxnPacket;

// Telemetry token and category lists extracted by the registration message.
class TelemetryToken
{
  public:
    TelemetryToken *FUN_00421D40(TxnPacket *fields); // 0x00421D40

  private:
    unsigned char token[0x100];
    unsigned char enabled[0x400];
    unsigned char disabled[0x400];
};

} // namespace Fesl
