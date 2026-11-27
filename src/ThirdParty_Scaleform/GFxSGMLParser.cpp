// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"
#include "gfx/Text/GFxSGMLParser.h"

// FUNCTION: 0x009851C0 GFxSGMLCharIter<char>::IsSpace
template bool GFxSGMLCharIter<char>::IsSpace(UInt32);

// FUNCTION: 0x009851E0 GFxSGMLCharIter<char>::IsDigit
template bool GFxSGMLCharIter<char>::IsDigit(UInt32);

// FUNCTION: 0x009852F0 GFxSGMLParser<char>::ParseInt
template bool GFxSGMLParser<char>::ParseInt(int *, const char *, size_t);

// FUNCTION: 0x00985380 GFxSGMLParser<char>::ParseFloat
template bool GFxSGMLParser<char>::ParseFloat(Float *, const char *, size_t);

// FUNCTION: 0x00985490 GFxSGMLParser<wchar_t>::ParseInt
template bool GFxSGMLParser<wchar_t>::ParseInt(int *, const wchar_t *, size_t);

// FUNCTION: 0x00985520 GFxSGMLParser<wchar_t>::ParseFloat
template bool GFxSGMLParser<wchar_t>::ParseFloat(Float *, const wchar_t *,
                                                 size_t);

// FUNCTION: 0x009856A0 GFxSGMLParser<char>::AppendToBuf
template void GFxSGMLParser<char>::AppendToBuf(const char *, size_t);

// FUNCTION: 0x009856F0 GFxSGMLParser<char>::AppendCharToBuf
template void GFxSGMLParser<char>::AppendCharToBuf(UInt32);

// FUNCTION: 0x00985740 GFxSGMLCharIter<char>::StrCompare
template int GFxSGMLCharIter<char>::StrCompare(const char *, const char *,
                                               size_t);

// FUNCTION: 0x009857F0 GFxSGMLParser<wchar_t>::AppendToBuf
template void GFxSGMLParser<wchar_t>::AppendToBuf(const wchar_t *, size_t);

// FUNCTION: 0x00985840 GFxSGMLParser<wchar_t>::AppendCharToBuf
template void GFxSGMLParser<wchar_t>::AppendCharToBuf(UInt32);

// FUNCTION: 0x00985880 GFxSGMLCharIter<wchar_t>::StrCompare
template int GFxSGMLCharIter<wchar_t>::StrCompare(const wchar_t *, const char *,
                                                  size_t);

// FUNCTION: 0x00986280 GFxSGMLParser<char>::ParseHexInt
template bool GFxSGMLParser<char>::ParseHexInt(UInt32 *, const char *, size_t);

// FUNCTION: 0x00986310 GFxSGMLCharIter<char>::DecodeEscapedChar
template UInt32 GFxSGMLCharIter<char>::DecodeEscapedChar();

// FUNCTION: 0x00986580 GFxSGMLCharIter<char>::StrCompare
template int GFxSGMLCharIter<char>::StrCompare(const char *, size_t,
                                               const char *, size_t);

// FUNCTION: 0x00986610 GFxSGMLParser<wchar_t>::ParseHexInt
template bool GFxSGMLParser<wchar_t>::ParseHexInt(UInt32 *, const wchar_t *,
                                                  size_t);

// FUNCTION: 0x00986910 GFxSGMLCharIter<wchar_t>::StrCompare
template int GFxSGMLCharIter<wchar_t>::StrCompare(const wchar_t *, size_t,
                                                  const wchar_t *, size_t);

// FUNCTION: 0x00986CD0 GFxSGMLCharIter<wchar_t>::operator++
template void GFxSGMLCharIter<wchar_t>::operator++();

// FUNCTION: 0x00986D00 GFxSGMLCharIter<char>::operator++
template void GFxSGMLCharIter<char>::operator++();

// FUNCTION: 0x00986ED0 GFxSGMLParser<char>::SkipName
template void GFxSGMLParser<char>::SkipName();

// FUNCTION: 0x00986F40 GFxSGMLParser<char>::SkipSpaces
template void GFxSGMLParser<char>::SkipSpaces();

// FUNCTION: 0x00986FA0 GFxSGMLParser<char>::SkipComment
template void GFxSGMLParser<char>::SkipComment();

// FUNCTION: 0x00987050 GFxSGMLParser<char>::SkipAttribute
template void GFxSGMLParser<char>::SkipAttribute();

// FUNCTION: 0x00987180 GFxSGMLParser<char>::ParseName
template void GFxSGMLParser<char>::ParseName(const char **, size_t *);

// FUNCTION: 0x00987290 GFxSGMLParser<wchar_t>::SkipName
template void GFxSGMLParser<wchar_t>::SkipName();

// FUNCTION: 0x00987300 GFxSGMLParser<wchar_t>::SkipSpaces
template void GFxSGMLParser<wchar_t>::SkipSpaces();

// FUNCTION: 0x00987360 GFxSGMLParser<wchar_t>::SkipComment
template void GFxSGMLParser<wchar_t>::SkipComment();

// FUNCTION: 0x00987410 GFxSGMLParser<wchar_t>::SkipAttribute
template void GFxSGMLParser<wchar_t>::SkipAttribute();

// FUNCTION: 0x00987570 GFxSGMLParser<wchar_t>::ParseName
template void GFxSGMLParser<wchar_t>::ParseName(const wchar_t **, size_t *);

// FUNCTION: 0x00988750 GFxSGMLParser<char>::GetNext
template int GFxSGMLParser<char>::GetNext();

// FUNCTION: 0x009889E0 GFxSGMLParser<char>::GetNextAttribute
template bool GFxSGMLParser<char>::GetNextAttribute(const char **, size_t *);

// FUNCTION: 0x00988AB0 GFxSGMLParser<char>::GetNextAttributeValue
template bool GFxSGMLParser<char>::GetNextAttributeValue(const char **,
                                                         size_t *);

// FUNCTION: 0x00988C80 GFxSGMLParser<char>::ParseStartElement
template bool GFxSGMLParser<char>::ParseStartElement(const char **, size_t *);

// FUNCTION: 0x00988D10 GFxSGMLParser<char>::ParseEndElement
template bool GFxSGMLParser<char>::ParseEndElement(const char **, size_t *);

// FUNCTION: 0x00988D80 GFxSGMLParser<char>::ParseContent
template bool GFxSGMLParser<char>::ParseContent(const char **, size_t *);

// FUNCTION: 0x00988F20 GFxSGMLParser<wchar_t>::GetNext
template int GFxSGMLParser<wchar_t>::GetNext();

// FUNCTION: 0x009891C0 GFxSGMLParser<wchar_t>::GetNextAttribute
template bool GFxSGMLParser<wchar_t>::GetNextAttribute(const wchar_t **,
                                                       size_t *);

// FUNCTION: 0x00989290 GFxSGMLParser<wchar_t>::GetNextAttributeValue
template bool GFxSGMLParser<wchar_t>::GetNextAttributeValue(const wchar_t **,
                                                            size_t *);

// FUNCTION: 0x00989470 GFxSGMLParser<wchar_t>::ParseStartElement
template bool GFxSGMLParser<wchar_t>::ParseStartElement(const wchar_t **,
                                                        size_t *);

// FUNCTION: 0x00989500 GFxSGMLParser<wchar_t>::ParseEndElement
template bool GFxSGMLParser<wchar_t>::ParseEndElement(const wchar_t **,
                                                      size_t *);

// FUNCTION: 0x00989570 GFxSGMLParser<wchar_t>::ParseContent
template bool GFxSGMLParser<wchar_t>::ParseContent(const wchar_t **, size_t *);
