namespace std {
class wstring {
public:
    wstring& operator=(const wchar_t* s);
    int unk[7];
};
}

class LocString {
public:
    void SetText(const wchar_t* text);
    unsigned char unk0;
    char pad0[7];
    std::wstring text;
    unsigned char pad1;
    unsigned char hasText;
    unsigned char isLiteral;
};

// FUNCTION: 0x004D1BB0
void LocString::SetText(const wchar_t* text)
{
    this->text.operator=(text);
    unk0 = 1;
    hasText = 1;
    isLiteral = 1;
}
