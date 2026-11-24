#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class EclipseGame {
public:
    char pad0[0x234];
    std::wstring locale;
    std::wstring GetLocaleOverride();
};

// FUNCTION: 0x005DD800
std::wstring EclipseGame::GetLocaleOverride()
{
    return locale;
}
