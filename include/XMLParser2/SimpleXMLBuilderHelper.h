#pragma once
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"
#include "XMLParser2/IXMLParser.h"
#pragma push_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#endif
#pragma push_macro("resource")
#define resource ptr
#include "Resources.h"
#pragma pop_macro("resource")
#pragma pop_macro("DAO_ADOPT_AREA_LOAD_TYPES")

namespace XMLParser2
{
class SimpleXMLBuilderHelper
{
  public:
    virtual ~SimpleXMLBuilderHelper(); // slot 0, 0x008521B0

    SimpleXMLBuilderHelper(ECBase::ECString *name, bool fromResources);
    void *xmlFileBuffer;
    Resources xmlResource;
    IXMLParser *xmlParser;
};
} // namespace XMLParser2
