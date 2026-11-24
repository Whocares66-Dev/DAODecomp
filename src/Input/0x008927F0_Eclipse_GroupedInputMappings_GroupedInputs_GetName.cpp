#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs {
public:
    int pad0[0x47];
    std::wstring name;
    std::wstring GetName();
};
}
}

// FUNCTION: 0x008927F0
std::wstring Eclipse::GroupedInputMappings::GroupedInputs::GetName()
{
    return name;
}
