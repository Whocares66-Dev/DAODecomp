#include "Online/DatedRecord.h"

// From src/Online/0x00485DE0_Online_DatedRecord_operator.cpp
// FUNCTION: 0x00485DE0
namespace Online
{
DatedRecord &DatedRecord::operator=(const DatedRecord &other)
{
    Fesl::FeslDateTime::operator=(other);
    this->first = other.first;
    this->second = other.second;
    this->unk44 = other.unk44;
    this->unk45 = other.unk45;
    this->unk48 = other.unk48;
    this->unk4c = other.unk4c;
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
