#pragma once

#include "Fesl/FeslUnknown_00439950.h"
#include "Online/DatedRecord.h"

namespace Fesl
{
// 0x0043C3A0 copies the 0x78-byte mapped value of the inner vector_map.
class FeslUnknown_0043C3A0 : public FeslUnknown_00439950
{
  public:
    FeslUnknown_0043C3A0();
    FeslUnknown_0043C3A0(const FeslUnknown_0043C3A0 &);            // 0x0043C3A0
    FeslUnknown_0043C3A0 &operator=(const FeslUnknown_0043C3A0 &); // 0x0043C430
    virtual ~FeslUnknown_0043C3A0();
    char key[32];
    int unk5C;
    int unk60;
    int unk64;
    FeslDateTime date;
    bool unk74;
};

typedef char InnerValueSize[sizeof(FeslUnknown_0043C3A0) == 0x78 ? 1 : -1];
} // namespace Fesl
