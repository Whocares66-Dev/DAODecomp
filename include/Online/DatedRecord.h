#pragma once
#include "ECBase/ECString.h"
#include "ECFileAccess/ImageTextInfo.h"

namespace Fesl {
class FeslDateTime {
public:
    FeslDateTime();
    ~FeslDateTime();
    FeslDateTime& operator=(const FeslDateTime& other);
private:
    int unk0[3];
};
}

namespace Online {
class DatedRecord : public Fesl::FeslDateTime {
public:
    DatedRecord();
    DatedRecord& operator=(const DatedRecord& other);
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
}
