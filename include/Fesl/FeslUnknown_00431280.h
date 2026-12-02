#pragma once

namespace Fesl
{
class FeslUnknown_0041F960;

// The login reply fields handler 8 reads (0x004341F0 builds one on the stack): the constructor 0x00431280 copies
// lkey, userId, encryptedLoginInfo and nuid out of the reply packet.
class FeslUnknown_00431280
{
  public:
    explicit FeslUnknown_00431280(FeslUnknown_0041F960 *reply); // 0x00431280

    FeslUnknown_0041F960 *reply;
    char lkey[128];                // +0x004
    int unk84;                     // +0x084
    __int64 userId;                // +0x088
    char encryptedLoginInfo[1024]; // +0x090
    char nuid[128];                // +0x490
};

} // namespace Fesl
