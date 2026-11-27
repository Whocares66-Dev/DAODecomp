#pragma once

namespace Fesl {

class FeslUnknown_0041F960;

// 0x004438B0 uses this object to read the userInfo list.
class FeslUnknown_00421D00 {
public:
    FeslUnknown_00421D00* FUN_00421D00(FeslUnknown_0041F960* fields); // 0x00421D00

private:
    int count;
    FeslUnknown_0041F960* owner;
};

} // namespace Fesl
