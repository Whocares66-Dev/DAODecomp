// Candidate for 0x0088E560 InputWord::ToIniText.

namespace std {
class wstring {
public:
    wchar_t buf[14];
    wstring() {}
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    void append(const wchar_t* s);
    void append(const wstring& s);
};
}

class InputNames {
public:
    static InputNames* Get();
    std::wstring NameOf(unsigned int* word);
};

class InputWord {
public:
    unsigned int* StripModifiers(unsigned int* out) const;
    std::wstring ToIniText() const;
    unsigned int value;
};

// FUNCTION: 0x0088E560
std::wstring InputWord::ToIniText() const {
    if (value == 0) {
        return L"";
    }
    std::wstring text(L"");
    if (value & 0x100000) text.append(L"Shift + ");
    if (value & 0x400000) text.append(L"Alt + ");
    if (value & 0x200000) text.append(L"Control + ");
    unsigned int local50;
    unsigned int* word = StripModifiers(&local50);
    text.append(InputNames::Get()->NameOf(word));
    return text;
}
