#pragma once
#include "Online/NameValueMap.h"

namespace XMLParser2
{
// An element's attributes as XMLBuilderBase::StartElement 0x008525E0 builds
// them: a NameValueMap made from an empty name (0x00489200 called with a
// default-constructed string in the argument area), filled with
// map[key].Assign(value).
class XMLAttributes : public Online::NameValueMap
{
  public:
    __forceinline XMLAttributes() : Online::NameValueMap(ECBase::ECString())
    {
    }
    ~XMLAttributes(); // 0x004847A0
};
} // namespace XMLParser2
