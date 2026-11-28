void *__cdecl XML_ParserCreate_MM(void *encoding, void *memsuite, void *nameSep);
void __cdecl XML_ParserFree(void *parser);

namespace XMLParser2
{
class ExpatParser
{
  public:
    static void *s_memorySuite[3];
    void *parser;
    ExpatParser();
    ~ExpatParser();
};
} // namespace XMLParser2

// FUNCTION: 0x008514F0
XMLParser2::ExpatParser::ExpatParser()
{
    parser = XML_ParserCreate_MM(0, &s_memorySuite, 0);
}

// From src/Resources/0x00851510_XMLParser2_ExpatParser_ExpatParser.cpp
// FUNCTION: 0x00851510
XMLParser2::ExpatParser::~ExpatParser()
{
    XML_ParserFree(parser);
}
