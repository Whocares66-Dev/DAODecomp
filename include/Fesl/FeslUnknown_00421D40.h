#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// Telemetry token and category lists extracted by the registration message.
class FeslUnknown_00421D40
{
  public:
    FeslUnknown_00421D40 *FUN_00421D40(FeslUnknown_0041F960 *fields); // 0x00421D40

  private:
    unsigned char token[0x100];
    unsigned char enabled[0x400];
    unsigned char disabled[0x400];
};

} // namespace Fesl
