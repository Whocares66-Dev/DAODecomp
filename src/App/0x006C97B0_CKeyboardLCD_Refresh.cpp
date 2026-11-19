// Candidate for 0x006C97B0 CKeyboardLCD::Refresh.

class KeyboardLCDTarget {
public:
    void FUN_008978D0(int flag);  // 0x008978D0, thiscall, ret 4
    void FUN_00897960();          // 0x00897960, thiscall, plain ret
};

class CKeyboardLCD {
public:
    virtual ~CKeyboardLCD();
    KeyboardLCDTarget* unk4;
    void Refresh();
};

// FUNCTION: 0x006C97B0
void CKeyboardLCD::Refresh()
{
    if (unk4 != 0) {
        unk4->FUN_008978D0(0);
        unk4->FUN_00897960();
        return;
    }
}
