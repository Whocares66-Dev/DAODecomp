#pragma once
#include "XMLParser2/ExpatApi.h"

namespace XMLParser2
{
// The four-byte Expat wrapper owned by XMLParser. The XML node builder
// parser has its own stack and a separate constructor and destructor.
class ExpatParser
{
  public:
    ExpatParser() throw();                // 0x008514F0
    ~ExpatParser() throw();               // 0x00851510
    bool Parse(void *buffer, int length); // 0x00851520

    static XML_Memory_Handling_Suite s_memorySuite;
    XML_Parser parser;
};
} // namespace XMLParser2
