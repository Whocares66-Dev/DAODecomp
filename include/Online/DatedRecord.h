#pragma once
#include "ECBase/ECString.h"
#include "Fesl/FeslDateTime.h"
#include "ECFileAccess/ImageTextInfo.h"

namespace Online
{
class DatedRecord
{
  public:
    DatedRecord();
    DatedRecord(const DatedRecord &other); // 0x00485C80
    DatedRecord &operator=(const DatedRecord &other);

  private:
    Fesl::FeslDateTime date;
    ECBase::ECString first;
    ECBase::ECString second;
    unsigned char flag44;
    unsigned char flag45;
    unsigned char pad46[2];
    int value48;
    int value4C;
    ECFileAccess::ImageTextInfo imageTextInfo;
};
} // namespace Online
