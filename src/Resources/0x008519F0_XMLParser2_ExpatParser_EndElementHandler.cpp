// Candidate for 0x008519F0 XMLParser2::ExpatParser::EndElementHandler.

namespace XMLParser2 {
class ExpatParser {
public:
    static bool s_active;
    void EndElement(const wchar_t* name);
    static void __cdecl EndElementHandler(void* userData, const wchar_t* name);
};
}

// FUNCTION: 0x008519F0
void __cdecl XMLParser2::ExpatParser::EndElementHandler(void* userData, const wchar_t* name) {
    if (s_active) {
        ((XMLParser2::ExpatParser*)userData)->EndElement(name);
    }
}
