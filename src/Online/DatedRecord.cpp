#include "Online/DatedRecord.h"

// From src/Online/0x00485DE0_Online_DatedRecord_operator.cpp
// FUNCTION: 0x00485DE0
namespace Online
{
DatedRecord &DatedRecord::operator=(const DatedRecord &other)
{
    date = other.date;
    this->first = other.first;
    this->second = other.second;
    this->flag44 = other.flag44;
    this->flag45 = other.flag45;
    this->value48 = other.value48;
    this->value4C = other.value4C;
    this->imageTextInfo = other.imageTextInfo;
    return *this;
}
} // namespace Online

// From src/Online/0x00486A90_Online_DatedRecord_DatedRecord.cpp
// FUNCTION: 0x00486A90
namespace Online
{
DatedRecord::DatedRecord() : imageTextInfo(ECBase::ECString())
{
}
} // namespace Online

// FUNCTION: 0x00485C80
Online::DatedRecord::DatedRecord(const DatedRecord &other)
    : date(other.date), first(other.first), second(other.second), flag44(other.flag44), flag45(other.flag45),
      value48(other.value48), value4C(other.value4C), imageTextInfo(other.imageTextInfo)
{
}
