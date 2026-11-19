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
    void* GetText();
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class KeyboardLCDTarget {
public:
    void FUN_008978D0(int a);
    void FUN_00897440(int a, void* b);
    void FUN_00897460(int a, int b);
    void FUN_008974A0(int a, int b);
    void FUN_00897960();
};

class CKeyboardLCD {
public:
    virtual ~CKeyboardLCD();
    KeyboardLCDTarget* unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    void ShowLoading();
    static void FormatText(wchar_t* buffer, const wchar_t* format, ...);
};

extern int DAT_00adef14;

// FUNCTION: 0x006C9D00
void CKeyboardLCD::ShowLoading()
{
    if (unk4 != 0) {
        unk4->FUN_008978D0(1);
        LocString name(0x52153);
        void* t = name.GetText();
        int iVar3;
        if (*(unsigned int*)((char*)t + 0x18) >= 8) {
            iVar3 = *(int*)((char*)t + 4);
        } else {
            iVar3 = (int)t + 4;
        }
        wchar_t buf[256];
        FormatText(buf, L"%ls...", iVar3);
        unk4->FUN_00897440(unk8, buf);
        unk4->FUN_00897440(unkC, &DAT_00adef14);
        unk4->FUN_00897440(unk10, &DAT_00adef14);
        unk4->FUN_00897460(unk1C, unk28);
        unk4->FUN_00897460(unk18, unk24);
        unk4->FUN_008974A0(unk1C, 0);
        unk4->FUN_008974A0(unk18, 0);
        unk4->FUN_00897960();
    }
}
