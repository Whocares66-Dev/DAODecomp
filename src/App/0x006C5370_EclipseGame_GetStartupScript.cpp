#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class EclipseGame {
public:
    std::wstring GetStartupScript();
private:
    char pad0[0x128];
    std::wstring startupScript;
};

// FUNCTION: 0x006C5370
std::wstring EclipseGame::GetStartupScript()
{
    return startupScript;
}
