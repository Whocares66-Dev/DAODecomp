#pragma once
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"
#include "XMLParser2/IXMLParser.h"
#include "Resources.h"

namespace XMLParser2
{
class SimpleXMLBuilderHelper
{
  public:
    virtual ~SimpleXMLBuilderHelper(); // slot 0, 0x008521B0

    SimpleXMLBuilderHelper(const ECBase::ECString &name, bool fromResources);
    void *xmlFileBuffer;
    Resources xmlResource;
    IXMLParser *xmlParser;
};
} // namespace XMLParser2
