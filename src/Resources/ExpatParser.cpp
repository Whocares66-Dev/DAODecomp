#include "XMLParser2/ExpatParser.h"
#include "ECBase/ECString.h"
#include "XMLParser2/ExpatApi.h"

int __cdecl XML_Parse(void* parser, const char* s, int len, int isFinal);
int __cdecl XML_GetErrorCode(void* parser);
int __cdecl XML_GetCurrentLineNumber(void* parser);
const wchar_t* __cdecl XML_ErrorString(int code);
void* __cdecl XML_ParserCreate_MM(void* encoding, void* memsuite, void* nameSep);

// FUNCTION: 0x00851520
bool XMLParser2::ExpatParser::Parse(void* buffer, int length) {
    int result = XML_Parse(parser, (const char*)buffer, length, 1);
    if (result == 0) {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        ECBase::ECString msg(L"Failed to parse XML file: ");
        msg.append(XML_ErrorString(code));
        msg.append(L"  Line Number: ");
        msg.append((long)line);
    } else if (result == 1) {
        return true;
    }
    return false;
}

// FUNCTION: 0x008519D0
void __cdecl XMLParser2::ExpatParser::CharacterDataHandler(void* userData, const wchar_t* s, int len) {
    if (s_active) {
        ((ExpatParser*)userData)->CharacterData(s, len);
    }
}

// FUNCTION: 0x008519F0
void __cdecl XMLParser2::ExpatParser::EndElementHandler(void* userData, const wchar_t* name) {
    if (s_active) {
        ((XMLParser2::ExpatParser*)userData)->EndElement(name);
    }
}

// FUNCTION: 0x00851A10
XMLParser2::ExpatParser::ExpatParser() : builderStack(0) {
    parser = XML_ParserCreate_MM(0, &s_memorySuite2, 0);
    s_active = 1;
}

// FUNCTION: 0x00851CC0
void __cdecl XMLParser2::ExpatParser::StartElementHandler(void* userData, const wchar_t* name, const wchar_t** attrs)
{
    if (s_active) {
        static_cast<ExpatParser*>(userData)->StartElement(name, attrs);
    }
}

// FUNCTION: 0x00851CE0
bool XMLParser2::ExpatParser::Parse(const char* buffer, int length, IBuilder* rootBuilder)
{
    XML_SetElementHandler(parser, StartElementHandler, EndElementHandler);
    XML_SetCharacterDataHandler(parser, CharacterDataHandler);
    XML_SetUserData(parser, this);
    builderStack.push_back(rootBuilder);
    int result = XML_Parse(parser, buffer, length, 1);
    if (result == 1) {
        return true;
    }
    if (result == 0) {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        ECBase::ECString msg(L"Failed to parse XML file: ");
        msg.append(XML_ErrorString(code));
        msg.append(L"  Line Number: ");
        msg.append((long)line);
    }
    return false;
}
