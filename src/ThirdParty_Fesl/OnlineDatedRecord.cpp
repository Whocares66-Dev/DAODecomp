// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DEASTL_USER_DEFINED_ALLOCATOR
#include "ECFileAccess/ImageTextInfo.h"
#include "Fesl/FeslDateTime.h"

namespace Online
{
class __declspec(novtable) FeslU11DatedRecord : public Fesl::FeslDateTime
{
  public:
    ECBase::ECString first;
    ECBase::ECString second;
    int pad44[3];
    ECFileAccess::ImageTextInfo image;
    ~FeslU11DatedRecord();
};

// Destroys the record's image and strings, then its date base.
// From src/ThirdParty_Fesl/0x00486B10_FUN_00486B10.cpp
// FUNCTION: 0x00486B10
FeslU11DatedRecord::~FeslU11DatedRecord()
{
}
} // namespace Online
