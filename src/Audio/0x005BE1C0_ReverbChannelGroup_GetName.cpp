#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class ReverbChannelGroup {
public:
    int unk0;
    int unk4;
    std::wstring name;
    std::wstring GetName();
};

// FUNCTION: 0x005BE1C0
std::wstring ReverbChannelGroup::GetName() {
    return name;
}
