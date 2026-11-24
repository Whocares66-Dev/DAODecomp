#include "XMLParser2/XMLParser.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00851740
void* __cdecl XMLParser2_CreateXMLParser(void* buffer, unsigned int length)
{
    return new XMLParser2::XMLParser(buffer, length);
}
