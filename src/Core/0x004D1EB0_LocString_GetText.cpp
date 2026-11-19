namespace std {
class wstring {
public:
    ~wstring();
};
}

class LocString {
public:
    void Resolve();
    unsigned char resolved;
    char pad0[3];
    int talkTableId;
    std::wstring text;
    void* GetText();
};

// FUNCTION: 0x004D1EB0
void* LocString::GetText()
{
    if (!resolved) {
        Resolve();
    }
    return &text;
}
