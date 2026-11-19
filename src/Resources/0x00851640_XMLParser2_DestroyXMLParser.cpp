namespace XMLParser2 {
class XMLParserBase {
public:
    virtual ~XMLParserBase() {}
};

// FUNCTION: 0x00851640
void __cdecl DestroyXMLParser(XMLParserBase* parser)
{
    if (parser != 0) {
        delete parser;
    }
}
}
