namespace ECBase {
    class ECString {
    public:
        bool operator==(void* other);
    };
}

namespace std {
    class wstring {
    public:
        ~wstring();
        int pad[7];
    };
}

class LocString {
public:
    bool operator==(LocString& other);
    void* GetText();
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

// FUNCTION: 0x004D1F00
bool LocString::operator==(LocString& other)
{
    if (other.stringId == 0xffffffff || isLiteral || other.isLiteral) {
        if (other.tlkFlag == tlkFlag) {
            if (((ECBase::ECString*)other.GetText())->operator==(GetText())) return true;
        }
    } else if (other.stringId == stringId && other.tlkFlag == tlkFlag) {
        return true;
    }
    return false;
}
