#pragma once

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

    static void *s_memorySuite[3];
    void *parser;
};
} // namespace XMLParser2

typedef char XMLParser2_ExpatParser_size_0x4[sizeof(XMLParser2::ExpatParser) == 0x4 ? 1 : -1];
