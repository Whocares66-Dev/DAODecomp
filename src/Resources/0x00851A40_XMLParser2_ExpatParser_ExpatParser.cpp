#include "XMLParser3000/ExpatParser.h"

void __cdecl XML_ParserFree(void *parser);

template <> __forceinline ECBase::ECDynArray<XMLParser3000::XMLNodeBuilder *>::~ECDynArray()
{
}
template <> void std::vector<XMLParser3000::XMLNodeBuilder *>::resize(size_type);
template <> void std::vector<XMLParser3000::XMLNodeBuilder *>::_Tidy() throw();

// FUNCTION: 0x00851A40
XMLParser3000::ExpatParser::~ExpatParser()
{
    XML_ParserFree(parser);
    builderStack.resize(0);
    s_active = 0;
}
