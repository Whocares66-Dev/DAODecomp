
void* __cdecl XML_ParserCreate_MM(void* encoding, void* memsuite, void* nameSep);

namespace XMLParser2 {
class ExpatParser {
public:
    static void* s_memorySuite[3];
    void* parser;
    ExpatParser();
};
}

namespace XMLParser2 {
class XMLParserBase {
public:
    virtual ~XMLParserBase() {}
};

// From src/Resources/0x008514F0_XMLParser2_ExpatParser_ExpatParser.cpp
// FUNCTION: 0x008514F0
XMLParser2::ExpatParser::ExpatParser() {
    parser = XML_ParserCreate_MM(0, &s_memorySuite, 0);
}

// From src/Resources/0x00851640_XMLParser2_DestroyXMLParser.cpp
// FUNCTION: 0x00851640
void __cdecl DestroyXMLParser(XMLParserBase* parser)
{
    if (parser != 0) {
        delete parser;
    }
}
}
