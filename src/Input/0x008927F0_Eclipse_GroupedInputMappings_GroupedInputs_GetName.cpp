namespace std {
struct wstring {
    wstring(const wstring& source);
    ~wstring();
};
}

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
