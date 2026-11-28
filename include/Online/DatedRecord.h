#pragma once
#include "ECBase/ECString.h"
#include "Fesl/FeslDate.h"
#include "ECFileAccess/ImageTextInfo.h"

namespace Fesl
{
class FeslDateTime : public FeslDate
{
  public:
    FeslDateTime();
    __forceinline ~FeslDateTime()
    {
    }
    FeslDateTime &operator=(const FeslDateTime &other);
    virtual int Parse(const char *text);                   // 0x0041DA80
    virtual void SetToNow();                               // 0x00422BC0
    virtual int ToString(char *buffer, unsigned int size); // 0x0041DBE0
    bool operator<(const FeslDateTime &other) const;       // 0x0041DC70
    bool operator==(const FeslDateTime &other) const;      // 0x0041DCE0
    __int64 ToTime64();                                    // 0x0041DB90
    signed char hour, minute, second;
};
} // namespace Fesl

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
    unsigned char unk44;
    unsigned char unk45;
    unsigned char pad46[2];
    int unk48;
    int unk4c;
    ECFileAccess::ImageTextInfo imageTextInfo;
};
} // namespace Online
