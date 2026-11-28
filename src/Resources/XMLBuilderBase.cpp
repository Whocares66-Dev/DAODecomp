#include "ECBase/ECString.h"
// The exe has the pool string's (pointer, count) constructor out of line
// (0x004C2540).
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
    const wchar_t *text, ECBase::PoolString::size_type count);
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/XMLAttributes.h"
#include "WideStringStream.h"

#include "XMLParser2/ExpatApi.h"

// FUNCTION: 0x00472490
void __cdecl XMLParser2::XMLBuilderBase::CharacterDataCallback(void *userData, const wchar_t *text, int count)
{
    static_cast<XMLBuilderBase *>(userData)->CharacterData(text, count);
}

// FUNCTION: 0x005076E0
void __cdecl XMLParser2::XMLBuilderBase::EndElementCallback(void *userData, unsigned short *name)
{
    static_cast<XMLBuilderBase *>(userData)->EndElement(name);
}

// FUNCTION: 0x008523F0
void __cdecl XMLParser2::XMLBuilderBase::StartElementCallback(void *userData, unsigned short *name,
                                                              unsigned short **attrs)
{
    static_cast<XMLBuilderBase *>(userData)->StartElement(name, attrs);
}

// FUNCTION: 0x00852410
void XMLParser2::XMLBuilderBase::EndElement(unsigned short *name)
{
    EndElement(ECBase::ECString((const wchar_t *)name));
}

// FUNCTION: 0x00852480
XMLParser2::XMLBuilderBase::XMLBuilderBase(IXMLParser *source)
{
    if (source != 0)
    {
        parser = (void *)source->GetExpatParser();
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
void XMLParser2::XMLBuilderBase::StartElement(unsigned short *name, unsigned short **attrs)
{
    XMLAttributes map;
    for (int i = 0; attrs[i] != 0; i += 2)
    {
        ECBase::ECString key((const wchar_t *)attrs[i]);
        ECBase::ECString &value = map[key];
        value.Assign((const wchar_t *)attrs[i + 1]);
    }
    StartElement(ECBase::ECString((const wchar_t *)name), map);
}
