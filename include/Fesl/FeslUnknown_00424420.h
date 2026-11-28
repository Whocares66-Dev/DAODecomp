#pragma once

#include "Fesl/FeslUnknown_0041CD10.h"

namespace Fesl
{

// The initialized tag packet at 0x00424420 and 0x00424460.
// Its first 0xC bytes are the value interface at 0x00AE19D0.
class FeslUnknown_00424420
{
  public:
    FeslUnknown_00424420();                                // 0x00424420
    FeslUnknown_00424420(unsigned char *buffer, int size); // 0x00424460

  private:
    FeslUnknown_0041CD10 value;
    unsigned char *data;
    int capacity;
    int length;
    int messageType;
    int flags;
    int status;
    int unk24;
    int format;
    bool unk2C;
    int unk30;
    int unk34;
    int unk38;
    bool unk3C;
};

typedef char FeslUnknown_00424420_size[sizeof(FeslUnknown_00424420) == 0x40 ? 1 : -1];

} // namespace Fesl
