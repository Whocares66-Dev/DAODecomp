#include "XMLParser2/ExpatParser.h"

extern "C"
{
    void *__cdecl XML_ParserCreate_MM(void *encoding, void *memsuite, void *nameSep);
    void __cdecl XML_ParserFree(void *parser);
}

// FUNCTION: 0x008514F0
XMLParser2::ExpatParser::ExpatParser() throw()
{
    parser = XML_ParserCreate_MM(0, &s_memorySuite, 0);
}

// From src/Resources/0x00851510_XMLParser2_ExpatParser_ExpatParser.cpp
// FUNCTION: 0x00851510
XMLParser2::ExpatParser::~ExpatParser()
{
    XML_ParserFree(parser);
}

#include "ECMemory/Pools.h"

// Expat's memory handling suite: malloc, realloc and free.
void *XMLParser2::ExpatParser::s_memorySuite[3] = {
    (void *)static_cast<void *(__cdecl *)(unsigned int)>(&::operator new), (void *)&ECMemory::ReallocateOrAllocate,
    (void *)static_cast<void(__cdecl *)(void *)>(&::operator delete)};
