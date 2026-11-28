// Candidate for 0x00851510 XMLParser2::ExpatParser::~ExpatParser. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

void __cdecl XML_ParserFree(void *parser);

namespace XMLParser2
{
class ExpatParser
{
  public:
    void *parser;
    ~ExpatParser();
};
} // namespace XMLParser2

// FUNCTION: 0x00851510
XMLParser2::ExpatParser::~ExpatParser()
{
    XML_ParserFree(parser);
}
