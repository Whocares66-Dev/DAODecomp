// The original translation unit of the object 0x008514F0..0x00851E00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "XMLParser2/ExpatParser.h"
#include "ECMemory/Pools.h"

extern "C"
{
    void *__cdecl XML_ParserCreate_MM(void *encoding, void *memsuite, void *nameSep);

    void __cdecl XML_ParserFree(void *parser);
}

#include "XMLParser3000/ExpatParser.h"
#include "ECBase/ECString.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/XMLAttributes.h"
#include "XMLParser3000/XMLNodeBuilder.h"

extern "C"
{
    int __cdecl XML_Parse(void *parser, const char *s, int len, int isFinal);

    int __cdecl XML_GetErrorCode(void *parser);

    int __cdecl XML_GetCurrentLineNumber(void *parser);

    const wchar_t *__cdecl XML_ErrorString(int code);

    __declspec(nothrow) void *__cdecl XML_ParserCreate_MM(void *encoding, void *memsuite, void *nameSep);
}

template __declspec(noinline) void std::vector<XMLParser3000::XMLNodeBuilder *>::resize(size_type);

#include "XMLParser2/XMLParser.h"

namespace XMLParser2
{
void __cdecl DestroyXMLParser(IXMLParser *parser);

IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

} // namespace XMLParser2

#include "XMLParser2/IXMLParser.h"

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

// Expat's memory handling suite: malloc, realloc and free.
void *XMLParser2::ExpatParser::s_memorySuite[3] = {
    (void *)static_cast<void *(__cdecl *)(unsigned int)>(&::operator new), (void *)&ECMemory::ReallocateOrAllocate,
    (void *)static_cast<void(__cdecl *)(void *)>(&::operator delete)};

// FUNCTION: 0x00851520
bool XMLParser2::ExpatParser::Parse(void *buffer, int length)
{
    int result = XML_Parse(parser, (const char *)buffer, length, 1);
    if (result == 0)
    {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        ECBase::ECString msg(L"Failed to parse XML file: ");
        msg.append(XML_ErrorString(code));
        msg.append(L"  Line Number: ");
        msg.append((long)line);
    }
    else if (result == 1)
    {
        return true;
    }
    return false;
}

// From src/Resources/0x00851610_XMLParser2_IXMLParser_GetExpatParser.cpp
// FUNCTION: 0x00851610
int XMLParser2::XMLParser::GetExpatParser()
{
    return unk4[0];
}

// From src/Resources/0x00851620_XMLParser2_IXMLParser_Parse.cpp
// FUNCTION: 0x00851620
bool XMLParser2::XMLParser::Parse()
{
    return expat->Parse(buffer, length);
}

// FUNCTION: 0x00851640
void __cdecl XMLParser2::DestroyXMLParser(IXMLParser *parser)
{
    delete parser;
}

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

// From src/Resources/0x00851690_XMLParser2_XMLParser_XMLParser.cpp
// FUNCTION: 0x00851690
XMLParser2::XMLParser::XMLParser(void *buffer, unsigned int length)
{
    this->buffer = buffer;
    this->length = length;
    this->expat = new ExpatParser;
}

// From src/Resources/0x00851710_XMLParser2_XMLParser_XMLParser.cpp
// FUNCTION: 0x00851710
XMLParser2::XMLParser::~XMLParser()
{
    delete this->expat;
}

// FUNCTION: 0x00851740
XMLParser2::IXMLParser *__cdecl XMLParser2::CreateXMLParser(void *buffer, unsigned int length)
{
    return new XMLParser2::XMLParser(buffer, length);
}

// FUNCTION: 0x00851830
void XMLParser3000::ExpatParser::CharacterData(const wchar_t *text, int len)
{
    XMLParser3000::XMLNodeBuilder *builder = builderStack.Back();
    if (builder)
    {
        builder->AppendText(const_cast<wchar_t *>(text), len);
    }
}

// FUNCTION: 0x00851850
void XMLParser3000::ExpatParser::EndElement(const wchar_t *name)
{
    // EndElement and EndChildElement use the XMLNodeBuilder slots at +0x14 and
    // +0x0C.
    typedef XMLParser3000::XMLNodeBuilder Node;
    Node *builder = builderStack.Back();
    if (builder == 0)
    {
        builderStack.pop_back();
        return;
    }
    builder->EndElement(name);
    builderStack.pop_back();
    bool handled = false;
    unsigned char allDestroy = 1;
    for (int i = (int)builderStack.size() - 1; i >= 0 && !handled; --i)
    {
        Node *parent = builderStack[i];
        bool destroy = false;
        if (parent != 0)
        {
            handled = parent->EndChildElement(name, builder, &destroy);
        }
        else
        {
            handled = true;
        }
        allDestroy = (allDestroy && destroy) ? 1 : 0;
    }
    if (allDestroy == 1)
    {
        delete builder;
    }
    if (!handled)
    {
        ECBase::ECString msg(L"XML file contains an orphaned node:");
        msg.append(name);
    }
}

// FUNCTION: 0x008519D0
void __cdecl XMLParser3000::ExpatParser::CharacterDataHandler(void *userData, const wchar_t *s, int len)
{
    if (s_active)
    {
        ((ExpatParser *)userData)->CharacterData(s, len);
    }
}

// FUNCTION: 0x008519F0
void __cdecl XMLParser3000::ExpatParser::EndElementHandler(void *userData, const wchar_t *name)
{
    if (s_active)
    {
        ((XMLParser3000::ExpatParser *)userData)->EndElement(name);
    }
}

// FUNCTION: 0x00851A10
XMLParser3000::ExpatParser::ExpatParser() : builderStack(0)
{
    parser = XML_ParserCreate_MM(0, &s_memorySuite2, 0);
    s_active = 1;
}

// FUNCTION: 0x00851A40
XMLParser3000::ExpatParser::~ExpatParser()
{
    XML_ParserFree(parser);
    builderStack.resize(0);
    s_active = 0;
}

// FUNCTION: 0x00851AB0
void XMLParser3000::ExpatParser::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    XMLParser2::XMLAttributes map;
    for (int i = 0; attrs[i] != 0; i += 2)
    {
        ECBase::ECString key(attrs[i]);
        ECBase::ECString &val = map[key];
        val.Assign(attrs[i + 1]);
    }

    ECBase::ECDynArray<XMLNodeBuilder *> *stack = &builderStack;
    int count = !stack->RawFirst() ? 0 : static_cast<int>(stack->RawLast() - stack->RawFirst());
    XMLNodeBuilder *builder = 0;
    while (count > 0 && builder == 0)
    {
        --count;
        XMLNodeBuilder **slot = stack->GetOrDefault(count);
        XMLParser3000::XMLNodeBuilder *current = *slot;
        if (current != 0)
        {
            builder = static_cast<XMLNodeBuilder *>(current->StartChildElement(name, &map));
        }
    }
    if (builder == 0)
    {
        ECBase::ECString msg(L"Unknown node in the XML file:");
        msg.append(name);
    }
    builderStack.push_back(builder);
}

// FUNCTION: 0x00851CC0
void __cdecl XMLParser3000::ExpatParser::StartElementHandler(void *userData, const wchar_t *name, const wchar_t **attrs)
{
    if (s_active)
    {
        static_cast<ExpatParser *>(userData)->StartElement(name, attrs);
    }
}

// FUNCTION: 0x00851CE0
bool XMLParser3000::ExpatParser::Parse(const char *buffer, int length, XMLNodeBuilder *rootBuilder)
{
    XML_SetElementHandler(parser, StartElementHandler, EndElementHandler);
    XML_SetCharacterDataHandler(parser, CharacterDataHandler);
    XML_SetUserData(parser, this);
    builderStack.push_back(rootBuilder);
    int result = XML_Parse(parser, buffer, length, 1);
    if (result == 1)
    {
        return true;
    }
    if (result == 0)
    {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        ECBase::ECString msg(L"Failed to parse XML file: ");
        msg.append(XML_ErrorString(code));
        msg.append(L"  Line Number: ");
        msg.append((long)line);
    }
    return false;
}

// Expat's memory handling suite: malloc, realloc and free.
void *XMLParser3000::ExpatParser::s_memorySuite2[3] = {
    (void *)static_cast<void *(__cdecl *)(unsigned int)>(&::operator new), (void *)&ECMemory::ReallocateOrAllocate,
    (void *)static_cast<void(__cdecl *)(void *)>(&::operator delete)};

unsigned char XMLParser3000::ExpatParser::s_active;
