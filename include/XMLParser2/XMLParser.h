#pragma once
#include "IXMLParser.h"

namespace XMLParser2
{
class ExpatParser;
class XMLParser : public IXMLParser
{
  public:
    XMLParser(void *buffer, unsigned int length);
    virtual ~XMLParser();
    virtual bool Parse();
    virtual XML_Parser GetExpatParser();
    ExpatParser *expat; // +0x04
    void *buffer;
    unsigned int length;
};
} // namespace XMLParser2
