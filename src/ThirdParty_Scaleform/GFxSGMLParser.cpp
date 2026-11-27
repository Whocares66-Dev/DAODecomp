// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"
#include "gfx/Text/GFxSGMLParser.h"

// FUNCTION: 0x00986610 GFxSGMLParser<wchar_t>::ParseHexInt
template bool GFxSGMLParser<wchar_t>::ParseHexInt(UInt32*, const wchar_t*, size_t);

// FUNCTION: 0x00986910 GFxSGMLCharIter<wchar_t>::StrCompare
template int GFxSGMLCharIter<wchar_t>::StrCompare(const wchar_t*, size_t, const wchar_t*, size_t);

// FUNCTION: 0x00986ED0 GFxSGMLParser<char>::SkipName
template void GFxSGMLParser<char>::SkipName();

// FUNCTION: 0x00987180 GFxSGMLParser<char>::ParseName
template void GFxSGMLParser<char>::ParseName(const char**, size_t*);

// FUNCTION: 0x00987290 GFxSGMLParser<wchar_t>::SkipName
template void GFxSGMLParser<wchar_t>::SkipName();

// FUNCTION: 0x00987300 GFxSGMLParser<wchar_t>::SkipSpaces
template void GFxSGMLParser<wchar_t>::SkipSpaces();

// FUNCTION: 0x00987360 GFxSGMLParser<wchar_t>::SkipComment
template void GFxSGMLParser<wchar_t>::SkipComment();

// FUNCTION: 0x00987410 GFxSGMLParser<wchar_t>::SkipAttribute
template void GFxSGMLParser<wchar_t>::SkipAttribute();

// FUNCTION: 0x00988C80 GFxSGMLParser<char>::ParseStartElement
template bool GFxSGMLParser<char>::ParseStartElement(const char**, size_t*);

// FUNCTION: 0x00988D10 GFxSGMLParser<char>::ParseEndElement
template bool GFxSGMLParser<char>::ParseEndElement(const char**, size_t*);

// FUNCTION: 0x009891C0 GFxSGMLParser<wchar_t>::GetNextAttribute
template bool GFxSGMLParser<wchar_t>::GetNextAttribute(const wchar_t**, size_t*);

// FUNCTION: 0x00989290 GFxSGMLParser<wchar_t>::GetNextAttributeValue
template bool GFxSGMLParser<wchar_t>::GetNextAttributeValue(const wchar_t**, size_t*);

// FUNCTION: 0x00989470 GFxSGMLParser<wchar_t>::ParseStartElement
template bool GFxSGMLParser<wchar_t>::ParseStartElement(const wchar_t**, size_t*);

// FUNCTION: 0x00989500 GFxSGMLParser<wchar_t>::ParseEndElement
template bool GFxSGMLParser<wchar_t>::ParseEndElement(const wchar_t**, size_t*);

// FUNCTION: 0x00989570 GFxSGMLParser<wchar_t>::ParseContent
template bool GFxSGMLParser<wchar_t>::ParseContent(const wchar_t**, size_t*);
