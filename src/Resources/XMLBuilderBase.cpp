#include "PCH/ResourcesPCH.h"
#include "ECBase/ECString.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "Online/NameValueMap.h"
#include "WideStringStream.h"

#include "XMLParser2/ExpatApi.h"

// FUNCTION: 0x008523F0
void __cdecl XMLParser2::XMLBuilderBase::StartElementCallback(void *userData, const wchar_t *name,
                                                              const wchar_t **attrs)
{
    static_cast<XMLBuilderBase *>(userData)->StartElement(name, attrs);
}

// FUNCTION: 0x00852410
void XMLParser2::XMLBuilderBase::EndElement(const wchar_t *name)
{
    EndElement(ECBase::ECString(name));
}

// FUNCTION: 0x00852480
XMLParser2::XMLBuilderBase::XMLBuilderBase(IXMLParser *source)
{
    if (source != 0)
    {
        parser = source->GetExpatParser();
        XML_ParserReset(parser, 0);
        XML_SetUserData(parser, this);
        XML_SetElementHandler(parser, StartElementCallback, EndElementCallback);
        XML_SetCharacterDataHandler(parser, CharacterDataCallback);
        return;
    }
    parser = 0;
}

#pragma inline_depth(0)
// FUNCTION: 0x00852530
void XMLParser2::XMLBuilderBase::CharacterData(const wchar_t *text, int count)
{
    WideStringStream stream;
    stream.ResetWideStringStream(ECBase::ECString(text, count));
    CharacterData(stream);
}

#pragma inline_depth(255)
// FUNCTION: 0x008525E0
void XMLParser2::XMLBuilderBase::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    Online::NameValueMap map((ECBase::ECString()));
    for (int i = 0; attrs[i] != 0; i += 2)
    {
        ECBase::ECString key(attrs[i]);
        ECBase::ECString &value = map[key];
        value.Assign(attrs[i + 1]);
    }
    StartElement(ECBase::ECString(name), map);
}
