#include "../../include/ECFileAccess/ImageTextInfo.h"

// From src/Resources/0x00484A70_ECFileAccess_ImageTextInfo_ImageTextInfo_constECFileAccess_ImageTextInfo.cpp
// FUNCTION: 0x00484A70
ECFileAccess::ImageTextInfo::ImageTextInfo(const ImageTextInfo& other)
    : entries(other.entries), defaultKey(other.defaultKey), defaultValue(other.defaultValue)
{
}

// From src/Resources/0x00484B40_ECFileAccess_ImageTextInfo_ImageTextInfo.cpp
// FUNCTION: 0x00484B40
ECFileAccess::ImageTextInfo::ImageTextInfo(ECBase::ECString value)
{
    defaultValue = value;
}

// From src/Resources/0x00484BF0_ECFileAccess_ImageTextInfo_ImageTextInfo.cpp
// FUNCTION: 0x00484BF0
ECFileAccess::ImageTextInfo::~ImageTextInfo()
{
}
