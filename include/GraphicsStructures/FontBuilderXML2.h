#pragma once
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IBuilder.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>
namespace XMLParser2
{
class IXMLParser;
}
namespace GraphicsStructures
{
class Font;

class FontBuilderXML2 : public XMLParser2::IBuilder
{
  public:
    virtual ~FontBuilderXML2();
    virtual void StartElement(const wchar_t *name, const wchar_t **attrs);
    virtual void EndElement(const wchar_t *name);
    virtual void CharacterData(const wchar_t *text, int count);
    virtual void ReadAttributes(const wchar_t **attrs);
    virtual Font *TakeResult();
    FontBuilderXML2(XMLParser2::IXMLParser *xmlParser, Font *font);

    Font *font;
    ECBase::ECDynArray<ECBase::ECString> items;
    bool resultReady;
    float glyphRects[0x80 * 4]; // +0x1C, read from the Font element's text, handed to Font::SetGlyphRects
    wchar_t *characterBuffer;
    unsigned characterCount;
    unsigned characterCapacity;
    bool insideMeta;
    XML_Parser parser;
};
} // namespace GraphicsStructures
