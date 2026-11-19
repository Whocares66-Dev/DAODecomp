// Candidate for 0x00851CC0 XMLParser2::ExpatParser::StartElementHandler.

namespace XMLParser2 {
class ExpatParser {
public:
    static bool s_active;
    void StartElement(const wchar_t* name, const wchar_t** attrs);
    static void __cdecl StartElementHandler(void* userData, const wchar_t* name, const wchar_t** attrs);
};
}

// FUNCTION: 0x00851CC0
void __cdecl XMLParser2::ExpatParser::StartElementHandler(void* userData, const wchar_t* name, const wchar_t** attrs) {
    if (s_active) {
        ((ExpatParser*)userData)->StartElement(name, attrs);
    }
}
