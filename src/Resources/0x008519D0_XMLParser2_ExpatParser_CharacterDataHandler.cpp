// Candidate for 0x008519D0 XMLParser2::ExpatParser::CharacterDataHandler. Check: python tools/daocheck.py <this file>

namespace XMLParser2 {
class ExpatParser {
public:
    static unsigned char s_active;
    void CharacterData(const wchar_t* text, int len);
    static void __cdecl CharacterDataHandler(void* userData, const wchar_t* s, int len);
};
}

// FUNCTION: 0x008519D0
void __cdecl XMLParser2::ExpatParser::CharacterDataHandler(void* userData, const wchar_t* s, int len) {
    if (s_active) {
        ((ExpatParser*)userData)->CharacterData(s, len);
    }
}
