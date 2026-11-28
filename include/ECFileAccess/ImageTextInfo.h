#pragma once
#include <map>
#include "ECBase/ECString.h"

namespace ECFileAccess
{
class ImageTextInfo
{
  public:
    ImageTextInfo(const ImageTextInfo &other);
    ImageTextInfo(ECBase::ECString value);
    ~ImageTextInfo();
    // DatedRecord::operator= 0x00485DE0 assigns it member by member behind a self
    // check
    ImageTextInfo &operator=(const ImageTextInfo &other)
    {
        if (this != &other)
        {
            entries = other.entries;
            defaultKey = other.defaultKey;
            defaultValue = other.defaultValue;
        }
        return *this;
    }
    std::map<ECBase::ECString, ECBase::ECString> entries;
    ECBase::ECString defaultKey;
    ECBase::ECString defaultValue;
};
} // namespace ECFileAccess
