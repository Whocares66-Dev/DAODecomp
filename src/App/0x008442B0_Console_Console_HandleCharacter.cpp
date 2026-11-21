namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
    wstring substr(unsigned pos, unsigned count) const;
    wstring operator+(const wstring& right) const;
};
}

namespace Console {
class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4(std::wstring* text, int flag);
    unsigned char pad0[0xED - 4];
    unsigned char unkED;
    unsigned char pad1[0xF8 - 0xEE];
    std::wstring unkF8;
    void AutoComplete();
    void SetOpen(unsigned char open);
    int GetField10C() const { return *(const int*)((const unsigned char*)this + 0x10C); }
    void HandleCharacter(unsigned short ch);
};
}

// FUNCTION: 0x008442B0
void Console::Console::HandleCharacter(unsigned short ch)
{
    unsigned n = (unsigned)GetField10C();
    switch (ch) {
    case 8:
        if (n > 0) {
            unkF8 = unkF8.substr(0, n - 1);
        }
        break;
    case 10:
    case 13:
        vfunction4(&unkF8, 0);
        SetOpen(0);
        break;
    case 9:
        AutoComplete();
        return;
    default: {
        wchar_t buf[2] = { ch, 0 };
        unkF8 = unkF8 + std::wstring(buf);
        break;
    }
    }
    unkED = 0;
}

