namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    char data[0x1c];
};
}

class LocString {
public:
    LocString(const wchar_t* s);
    void AssignText(const std::wstring& s);
    char pad0[8];
    std::wstring text;
    char pad1[4];
};

// FUNCTION: 0x004D1CD0
LocString::LocString(const wchar_t* s) {
    AssignText(std::wstring(s));
}
