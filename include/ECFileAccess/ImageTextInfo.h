#pragma once
#include "WStringMap.h"

template <> __forceinline WStringMap<ECBase::ECString>::WStringMap()
{
}

template <>
__forceinline WStringMap<ECBase::ECString>::WStringMap(const WStringMap &other)
    : map(other.map), name(other.name), defaultValue(other.defaultValue)
{
}

template <> __forceinline WStringMap<ECBase::ECString>::~WStringMap()
{
}

namespace ECFileAccess
{
// The inherited name and default value are the fallback EXIF key and value.
class ImageTextInfo : public WStringMap<ECBase::ECString>
{
  public:
    ImageTextInfo(const ImageTextInfo &other); // 0x00484A70
    ImageTextInfo(ECBase::ECString value);     // 0x00484B40
    ~ImageTextInfo();                          // 0x00484BF0
    // DatedRecord::operator= (0x00485DE0) inlines this copy.
    ImageTextInfo &operator=(const ImageTextInfo &other)
    {
        if (this != &other)
        {
            map = other.map;
            name = other.name;
            defaultValue = other.defaultValue;
        }
        return *this;
    }
};
} // namespace ECFileAccess

typedef char ImageTextInfo_size[sizeof(ECFileAccess::ImageTextInfo) == 0x44 ? 1 : -1];
