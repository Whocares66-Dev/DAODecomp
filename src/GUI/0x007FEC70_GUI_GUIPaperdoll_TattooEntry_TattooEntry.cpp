#pragma strict_gs_check(on)
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace GUI {
class GUIPaperdoll {
public:
    struct TattooEntry {
        std::wstring name;
        int component;
        __forceinline TattooEntry(const std::wstring& value, const int& part)
            : name(value), component(part) {}
    };
};
}

typedef GUI::GUIPaperdoll::TattooEntry TattooEntry;

// FUNCTION: 0x007FEC70
TattooEntry __cdecl FUN_007FEC70(std::wstring name, int component)
{
    return TattooEntry(name, component);
}
