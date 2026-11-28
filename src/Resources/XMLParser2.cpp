#include "XMLParser2/XMLParser.h"

namespace XMLParser2
{
void __cdecl DestroyXMLParser(IXMLParser *parser);
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
} // namespace XMLParser2

// FUNCTION: 0x00851640
void __cdecl XMLParser2::DestroyXMLParser(IXMLParser *parser)
{
    delete parser;
}

// FUNCTION: 0x00851740
XMLParser2::IXMLParser *__cdecl XMLParser2::CreateXMLParser(void *buffer, unsigned int length)
{
    return new XMLParser2::XMLParser(buffer, length);
}
