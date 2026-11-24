#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class CCModule {
public:
    char pad0[0x230];
    std::wstring name;
    std::wstring ForScript_GetName();
};

// FUNCTION: 0x0051B370
std::wstring CCModule::ForScript_GetName()
{
    return name;
}
