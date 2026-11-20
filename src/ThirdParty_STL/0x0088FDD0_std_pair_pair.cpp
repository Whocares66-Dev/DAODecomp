#include <utility>

namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other);
    wstring& operator=(const wstring& other) const;
    ~wstring();
    int pad[7];
};
}

class InputModeGroup {
public:
    InputModeGroup();
    InputModeGroup(const InputModeGroup& other);
    InputModeGroup& operator=(const InputModeGroup& other) const;
    char pad[0x6c];
};

// FUNCTION: 0x0088FDD0 std::pair<std::wstring const,InputModeGroup>::pair<std::wstring const,InputModeGroup>
template class std::pair<const std::wstring, InputModeGroup>;
