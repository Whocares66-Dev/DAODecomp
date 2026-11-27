#include "XMLParser2/ExpatParser.h"
#include "ECBase/ECString.h"
#include <vector>

int __cdecl XML_Parse(void* parser, const char* s, int len, int isFinal);

int __cdecl XML_GetErrorCode(void* parser);

int __cdecl XML_GetCurrentLineNumber(void* parser);

void* __cdecl XML_ErrorString(int code);

void* __cdecl XML_ParserCreate_MM(void* encoding, void* memsuite, void* nameSep);

// FUNCTION: 0x00851520
bool XMLParser2::ExpatParser::Parse(void* buffer, int length) {
    int result = XML_Parse(parser, (const char*)buffer, length, 1);
    if (result == 0) {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        ECBase::ECString msg(L"Failed to parse XML file: ");
        msg.append((const wchar_t*)XML_ErrorString(code));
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
