namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
    int unk[7];
};
}

class LocString {
public:
    void* LocString_copy(void* other);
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
void* LocString::LocString_copy(void* other)
{
    resolved = *(unsigned char*)other;
    stringId = *(unsigned int*)((char*)other + 4);
    text.wstring_copy((char*)other + 8);
    tlkFlag = *(unsigned char*)((char*)other + 0x24);
    hasText = *(unsigned char*)((char*)other + 0x25);
    isLiteral = *(unsigned char*)((char*)other + 0x26);
    return this;
}
