// Candidate for 0x00852060 XMLParser2::SimpleXMLBuilder::Parse.

namespace XMLParser2 {
class XMLParser {
public:
    virtual ~XMLParser();
    virtual bool Parse();
};

class SimpleXMLBuilder {
public:
    bool Parse();
    int pad0[3];
    XMLParser* parser;
};
}

// FUNCTION: 0x00852060
bool XMLParser2::SimpleXMLBuilder::Parse()
{
    if (parser != 0) {
        if (parser->Parse()) {
            return true;
        }
    }
    return false;
}
