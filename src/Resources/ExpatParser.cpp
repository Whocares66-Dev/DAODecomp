#include "XMLParser2/ExpatParser.h"
#include "ECBase/ECString.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/XMLAttributes.h"
#include "XMLParser3000/XMLNodeBuilder.h"

int __cdecl XML_Parse(void *parser, const char *s, int len, int isFinal);
int __cdecl XML_GetErrorCode(void *parser);
int __cdecl XML_GetCurrentLineNumber(void *parser);
const wchar_t *__cdecl XML_ErrorString(int code);
void *__cdecl XML_ParserCreate_MM(void *encoding, void *memsuite, void *nameSep);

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

// FUNCTION: 0x00851830
void XMLParser2::ExpatParser::CharacterData(const wchar_t *text, int len)
{
    XMLParser3000::XMLNodeBuilder *builder = reinterpret_cast<XMLParser3000::XMLNodeBuilder *>(builderStack.Back());
    if (builder)
    {
        builder->AppendText(const_cast<wchar_t *>(text), len);
    }
}

// FUNCTION: 0x00851850
void XMLParser2::ExpatParser::EndElement(const wchar_t *name)
{
    // EndElement and EndChildElement use the XMLNodeBuilder slots at +0x14 and
    // +0x0C.
    typedef XMLParser3000::XMLNodeBuilder Node;
    Node *builder = reinterpret_cast<Node *>(builderStack.Back());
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
        Node *parent = reinterpret_cast<Node *>(builderStack[i]);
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
void __cdecl XMLParser2::ExpatParser::CharacterDataHandler(void *userData, const wchar_t *s, int len)
{
    if (s_active)
    {
        ((ExpatParser *)userData)->CharacterData(s, len);
    }
}

// FUNCTION: 0x008519F0
void __cdecl XMLParser2::ExpatParser::EndElementHandler(void *userData, const wchar_t *name)
{
    if (s_active)
    {
        ((XMLParser2::ExpatParser *)userData)->EndElement(name);
    }
}

// FUNCTION: 0x00851A10
XMLParser2::ExpatParser::ExpatParser() throw() : builderStack(0)
{
    parser = XML_ParserCreate_MM(0, &s_memorySuite2, 0);
    s_active = 1;
}

// FUNCTION: 0x00851AB0
void XMLParser2::ExpatParser::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    XMLAttributes map;
    for (int i = 0; attrs[i] != 0; i += 2)
    {
        ECBase::ECString key(attrs[i]);
        ECBase::ECString &val = map[key];
        val.Assign(attrs[i + 1]);
    }

    ECBase::ECDynArray<IBuilder *> *stack = &builderStack;
    int count = !stack->RawFirst() ? 0 : static_cast<int>(stack->RawLast() - stack->RawFirst());
    IBuilder *builder = 0;
    while (count > 0 && builder == 0)
    {
        --count;
        IBuilder **slot = stack->GetOrDefault(count);
        XMLParser3000::XMLNodeBuilder *current = reinterpret_cast<XMLParser3000::XMLNodeBuilder *>(*slot);
        if (current != 0)
        {
            builder = reinterpret_cast<IBuilder *>(current->StartChildElement(name, &map));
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
void __cdecl XMLParser2::ExpatParser::StartElementHandler(void *userData, const wchar_t *name, const wchar_t **attrs)
{
    if (s_active)
    {
        static_cast<ExpatParser *>(userData)->StartElement(name, attrs);
    }
}

// FUNCTION: 0x00851CE0
bool XMLParser2::ExpatParser::Parse(const char *buffer, int length, IBuilder *rootBuilder)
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
