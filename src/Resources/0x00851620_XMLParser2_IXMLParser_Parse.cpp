// Candidate for 0x00851620 XMLParser2::IXMLParser::Parse. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace XMLParser2 {
class ExpatParser {
public:
    bool Parse(void* buffer, int length);
};

class IXMLParser {
public:
    virtual ~IXMLParser();
    virtual bool Parse() = 0;
    virtual void* GetExpatParser() = 0;
    ExpatParser* expat;
    void* buffer;
    int length;
};
}

// FUNCTION: 0x00851620
bool XMLParser2::IXMLParser::Parse() {
    return expat->Parse(buffer, length);
}
