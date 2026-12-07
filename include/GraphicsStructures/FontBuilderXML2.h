#pragma once
#include "XMLParser2/IBuilder.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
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
    virtual void StartElement(unsigned short *name, unsigned short **attrs);
    virtual void EndElement(unsigned short *name);
    virtual void CharacterData(const wchar_t *text, int count);
    virtual void ReadAttributes(const wchar_t **attrs);
    virtual void *TakeResult();
    FontBuilderXML2(XMLParser2::IXMLParser *xmlParser, void *sink);

    Font *font;
    ECBase::ECDynArray<ECBase::ECString> items;
    bool resultReady;
    char pad19[0x81c - 0x19];
    wchar_t *characterBuffer;
    int characterCount;
    int characterCapacity;
    bool insideMeta;
    void *parser;
};
} // namespace GraphicsStructures
