#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();
// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x004C2510 std::wstring::wstring_copy cannot be right as a member name: it is the std::wstring copy constructor. Candidate is `std::wstring EclipseGame::GetVOLanguageOverride() { return voLanguage; }` with `wstring(const wstring&)` and `~wstring()` declared. 0 bytes differ (score 4, only the name reference differs). The by-value return gives the push ecx and `mov [esp+8],0` flag.


class EclipseGame {
public:
    char pad0[0x218];
    std::wstring voLanguage;
    std::wstring GetVOLanguageOverride();
};

// FUNCTION: 0x005DD7D0
std::wstring EclipseGame::GetVOLanguageOverride()
{
    return voLanguage;
}
