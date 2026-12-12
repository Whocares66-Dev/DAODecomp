#pragma once
#include "ECBase/ECString.h"
#include "Online/NameValueMap.h"
#include "XMLParser3000/XMLNodeBuilder.h"

namespace GraphicsStructures
{
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    virtual ~MorphPartXMLBuilder();                                  // slot 0, scalar deleting destructor 0x00587E10
    virtual void ReadAttributes(Online::NameValueMap *attributeMap); // slot 1, 0x00589C70
    MorphPartXMLBuilder();                                           // 0x00587D50
    ECBase::ECString morphName;                                      // +0x10
};
} // namespace GraphicsStructures
