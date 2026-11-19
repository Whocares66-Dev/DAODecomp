namespace std {
    class wstring {
    public:
        wstring& operator=(const wstring& other);
    };
}

class LocString {
public:
    LocString& operator=(const LocString& other);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    char pad1[0x24 - 0x8 - sizeof(std::wstring)];
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

// FUNCTION: 0x00401E90
LocString& LocString::operator=(const LocString& other)
{
    resolved = other.resolved;
    stringId = other.stringId;
    text = other.text;
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
    return *this;
}
