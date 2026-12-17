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

  private:
    Fesl::FeslDateTime date;
    ECBase::ECString first;
    ECBase::ECString second;
    unsigned char flag44;
    unsigned char flag45;
    int value48;
    int value4C;
    ECFileAccess::ImageTextInfo imageTextInfo;
};
} // namespace Online
