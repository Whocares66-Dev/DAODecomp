#pragma once
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "XMLParser3000/XMLNodeBuilder.h"

namespace Online
{
class NameValueMap;
}

namespace GraphicsStructures
{
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    virtual ~MorphPartXMLBuilder();                  // slot 0, 0x00587E10
    virtual void ReadAttributes(Online::NameValueMap *attributeMap); // 0x00589C70
    MorphPartXMLBuilder();                           // 0x00587D50
    ECBase::ECString morphName;                      // +0x10
};
} // namespace GraphicsStructures
