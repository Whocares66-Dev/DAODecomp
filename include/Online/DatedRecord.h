#pragma once
#include "ECBase/ECString.h"
#include "ECFileAccess/ImageTextInfo.h"

namespace Fesl
{
class FeslDateTime
{
  public:
    FeslDateTime();
    ~FeslDateTime();
    FeslDateTime &operator=(const FeslDateTime &other);
    __int64 ToTime64(); // 0x0041DB90
    short unk0;
    short unk2;
    short unk4;
    short year;
    int unk8;
};
} // namespace Fesl

namespace Online
{
class DatedRecord : public Fesl::FeslDateTime
{
  public:
    DatedRecord();
    DatedRecord &operator=(const DatedRecord &other);

  private:
    ECBase::ECString first;
    ECBase::ECString second;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char pad46[2];
    int unk48;
    int unk4c;
    ECFileAccess::ImageTextInfo imageTextInfo;
};
} // namespace Online
