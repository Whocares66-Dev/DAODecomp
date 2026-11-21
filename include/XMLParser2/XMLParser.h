#pragma once
namespace XMLParser2 {
class ExpatParser {
public:
    ExpatParser();
    ~ExpatParser() throw();
    bool Parse(void* buffer, int length);
private:
    int pad0;
};
class IXMLParser {
public:
    virtual ~IXMLParser() {}
    virtual bool Parse() = 0;
    virtual int GetExpatParser() = 0;
};
class XMLParser : public IXMLParser {
public:
    XMLParser(void* buffer, unsigned int length);
    virtual ~XMLParser();
    virtual bool Parse();
    virtual int GetExpatParser();
    union { ExpatParser* expat; int* unk4; };
    void* buffer;
    unsigned int length;
};
}
