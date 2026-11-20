void* __cdecl operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace XMLParser2 { class XMLParser; }

namespace XMLParser2 {
class ExpatParser {
public:
    ExpatParser();
private:
    int pad0;
};

class IXMLParser {
public:
    virtual ~IXMLParser();
    virtual bool Parse();
    virtual void* GetExpatParser();
};

class XMLParser : public XMLParser2::IXMLParser {
public:
    XMLParser(void* buffer, unsigned int length);
    virtual ~XMLParser();
    virtual bool Parse();
    virtual void* GetExpatParser();
private:
    ExpatParser* expat;
    void* buffer;
    unsigned int length;
};
}

// FUNCTION: 0x00851690
XMLParser2::XMLParser::XMLParser(void* buffer, unsigned int length)
{
    this->buffer = buffer;
    this->length = length;
    void* p = operator_new(4);
    if (p != 0)
        p = new (p) XMLParser2::ExpatParser();
    else
        p = 0;
    this->expat = (XMLParser2::ExpatParser*)p;
}
