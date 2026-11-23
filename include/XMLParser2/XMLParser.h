#pragma once
#include "IXMLParser.h"

namespace XMLParser2 {
class ExpatParser {
public:
    ExpatParser();
    ~ExpatParser() throw();
    bool Parse(void* buffer, int length);
private:
    int pad0;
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
