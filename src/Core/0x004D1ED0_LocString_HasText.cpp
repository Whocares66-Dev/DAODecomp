namespace std {
class wstring {
public:
    ~wstring();
};
}

class LocString {
public:
    int HasText();
    unsigned char EnsureResolved();
    void* GetText();
    unsigned char resolved;
    char pad0[3];
    int talkTableId;
    std::wstring text;
};

// FUNCTION: 0x004D1ED0
int LocString::HasText()
{
    if (EnsureResolved()) {
        if (*(int*)((char*)GetText() + 0x14) != 0) {
            return 1;
        }
    }
    return 0;
}
