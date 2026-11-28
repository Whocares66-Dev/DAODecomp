#include "XMLParser2/XMLParser.h"
#include "XMLParser2/ExpatParser.h"

// From src/Resources/0x00851610_XMLParser2_IXMLParser_GetExpatParser.cpp
// FUNCTION: 0x00851610
int XMLParser2::XMLParser::GetExpatParser()
{
    return unk4[0];
}

// From src/Resources/0x00851620_XMLParser2_IXMLParser_Parse.cpp
// FUNCTION: 0x00851620
bool XMLParser2::XMLParser::Parse()
{
    return expat->Parse(buffer, length);
}

// From src/Resources/0x00851690_XMLParser2_XMLParser_XMLParser.cpp
// FUNCTION: 0x00851690
XMLParser2::XMLParser::XMLParser(void *buffer, unsigned int length)
{
    this->buffer = buffer;
    this->length = length;
    this->expat = new ExpatParser;
}

// From src/Resources/0x00851710_XMLParser2_XMLParser_XMLParser.cpp
// FUNCTION: 0x00851710
XMLParser2::XMLParser::~XMLParser()
{
    delete this->expat;
}
