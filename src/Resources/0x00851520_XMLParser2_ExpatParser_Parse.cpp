// Candidate for 0x00851520 XMLParser2::ExpatParser::Parse.

namespace std {
class wstring {
public:
    wchar_t* ptr;
    int size;
    int capacity;
    wchar_t buf[8];
    wstring(const wchar_t* s);
    ~wstring();
    void* append(const wchar_t* ptr);
    void FUN_004C3700(int value);
};
}

int __cdecl XML_Parse(void* parser, const char* s, int len, int isFinal);
int __cdecl XML_GetErrorCode(void* parser);
int __cdecl XML_GetCurrentLineNumber(void* parser);
void* __cdecl XML_ErrorString(int code);

namespace XMLParser2 {
class ExpatParser {
public:
    void* parser;
    bool Parse(void* buffer, int length);
};
}

// FUNCTION: 0x00851520
bool XMLParser2::ExpatParser::Parse(void* buffer, int length) {
    int result = XML_Parse(parser, (const char*)buffer, length, 1);
    if (result == 0) {
        int code = XML_GetErrorCode(parser);
        int line = XML_GetCurrentLineNumber(parser);
        std::wstring msg(L"Failed to parse XML file: ");
        msg.append((const wchar_t*)XML_ErrorString(code));
        msg.append(L"  Line Number: ");
        msg.FUN_004C3700(line);
    } else if (result == 1) {
        return true;
    }
    return false;
}
