#include "../../include/XMLParser2/XMLParser.h"

void* __cdecl operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace ECMemory {
void operator_delete(void* p) throw();
}

// From src/Resources/0x00851610_XMLParser2_IXMLParser_GetExpatParser.cpp
// FUNCTION: 0x00851610
int XMLParser2::XMLParser::GetExpatParser()
{
    return unk4[0];
}

// From src/Resources/0x00851620_XMLParser2_IXMLParser_Parse.cpp
// FUNCTION: 0x00851620
bool XMLParser2::XMLParser::Parse() {
    return expat->Parse(buffer, length);
}

// From src/Resources/0x00851690_XMLParser2_XMLParser_XMLParser.cpp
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

// From src/Resources/0x00851710_XMLParser2_XMLParser_XMLParser.cpp
// FUNCTION: 0x00851710
XMLParser2::XMLParser::~XMLParser()
{
    ExpatParser* p = this->expat;
    if (p != 0) {
        p->~ExpatParser();
        ECMemory::operator_delete(p);
    }
}

