#pragma once
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "XMLParser3000/XMLNodeBuilder.h"

namespace GraphicsStructures
{
class MorphPartXMLBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    virtual ~MorphPartXMLBuilder();                  // slot 0, 0x00587E10
    virtual void ReadAttributes(XMLParser2::XMLAttributes *attributeMap); // 0x00589C70
    MorphPartXMLBuilder();                           // 0x00587D50
    ECBase::ECString morphName;                      // +0x10
};
} // namespace GraphicsStructures
