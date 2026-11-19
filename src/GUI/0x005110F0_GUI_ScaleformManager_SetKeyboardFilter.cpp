// Candidate for 0x005110F0 GUI::ScaleformManager::SetKeyboardFilter.

namespace std {
class wstring {
public:
    int pad0[5];
    int len;
    int pad1[1];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class InputModes {
public:
    static InputModes* Get();
    void Pop(std::wstring* name);
    void Push(std::wstring* name);
};

namespace GUI {
class ScaleformManager {
public:
    char pad0[0x1c8];
    std::wstring keyboardFilter;
    void SetKeyboardFilter(std::wstring* field);
};
}

// FUNCTION: 0x005110F0
void GUI::ScaleformManager::SetKeyboardFilter(std::wstring* field) {
    if (field->len == 0) {
        std::wstring name(L"GUITextInput");
        InputModes::Get()->Pop(&name);
    } else {
        std::wstring name(L"GUITextInput");
        InputModes::Get()->Push(&name);
    }
    keyboardFilter = *field;
}
