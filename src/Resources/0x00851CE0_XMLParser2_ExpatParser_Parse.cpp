#include "XMLParser2/ExpatParser.h"
#include "ECBase/ECString.h"

void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
void __cdecl XML_SetCharacterDataHandler(void* parser, void* handler);
int __cdecl XML_GetCurrentLineNumber(void* parser);
const wchar_t* __cdecl XML_ErrorString(int code);
int __cdecl XML_GetErrorCode(void* parser);
int __cdecl XML_Parse(void* parser, const char* s, int len, int isFinal);

// FUNCTION: 0x00851CE0
bool XMLParser2::ExpatParser::Parse(const char* buffer, int length, IBuilder* rootBuilder)
{
    XML_SetElementHandler(parser, StartElementHandler, EndElementHandler);
    XML_SetCharacterDataHandler(parser, CharacterDataHandler);
    XML_SetUserData(parser, this);
    builderStack.push_back(rootBuilder);
    int r = XML_Parse(parser, buffer, length, 1);
    if (r == 1) {
        return true;
    }
    if (r == 0) {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        ECBase::ECString msg(L"Failed to parse XML file: ");
        msg.append(XML_ErrorString(code));
        msg.append(L"  Line Number: ");
        msg.append((long)line);
    }
    return false;
}
