#include "ECFileAccess/ImageTextInfo.h" // verified class header (tools/adopt.py)

namespace ECFileAccess
{
}
namespace Fesl
{
class FeslDate
{
  public:
    virtual ~FeslDate()
    {
    }
    int pad4[2];
};
class FeslDateTime : public FeslDate
{
  public:
    ~FeslDateTime()
    {
    }
};
} // namespace Fesl
namespace Online
{
class __declspec(novtable) DatedRecord : public Fesl::FeslDateTime
{
  public:
    ECBase::ECString first;
    ECBase::ECString second;
    int pad44[3];
    ECFileAccess::ImageTextInfo image;
    ~DatedRecord();
};
// Destroys the record's image and strings, then its date base.
// FUNCTION: 0x00486B10
DatedRecord::~DatedRecord()
{
}
} // namespace Online
