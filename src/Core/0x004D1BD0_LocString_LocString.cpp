namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

class LocString {
public:
    LocString();
    void Reset();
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

// FUNCTION: 0x004D1BD0
LocString::LocString()
{
    Reset();
}
