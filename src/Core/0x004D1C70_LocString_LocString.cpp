namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char data[0x1c];
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* SetStringId(unsigned int stringId);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

// FUNCTION: 0x004D1C70
LocString::LocString(unsigned int stringId)
{
    SetStringId(stringId);
}
