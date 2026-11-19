namespace std {
class wstring {
public:
    wstring(const wstring& source);
    wstring();
    int unk[7];
};
}

class LocString {
public:
    LocString(const LocString& other);
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

// FUNCTION: 0x005D40D0
LocString::LocString(const LocString& other)
    : resolved(other.resolved), stringId(other.stringId), text(other.text)
{
    tlkFlag = other.tlkFlag;
    hasText = other.hasText;
    isLiteral = other.isLiteral;
}
