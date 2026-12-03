#include "XMLParser2/IXMLParser.h"

// From src/Resources/0x00851660_XMLParser2_IXMLParser_IXMLParser.cpp
// Emit the canonical inline destructor in its owning translation unit.
// FUNCTION: 0x00851660 XMLParser2::IXMLParser::~IXMLParser
#pragma inline_depth(0)
namespace
{
template <class T> void DestroyInPlace(T *object)
{
    object->T::~T();
}
template void DestroyInPlace(XMLParser2::IXMLParser *);
} // namespace
#pragma inline_depth()
