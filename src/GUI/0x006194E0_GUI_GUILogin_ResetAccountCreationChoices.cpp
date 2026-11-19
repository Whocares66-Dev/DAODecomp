namespace GUI {

class AccountChoice {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void Reset(int value);
};

class GUILogin {
public:
    int pad0[0x188 / 4];
    AccountChoice choice188;
    int pad1[(0x198 - 0x18c) / 4];
    AccountChoice choice198;
    int pad2[(0x1a8 - 0x19c) / 4];
    AccountChoice choice1a8;
    int pad3[(0x1e0 - 0x1ac) / 4];
    AccountChoice choice1e0;
    int pad4[(0x1f0 - 0x1e4) / 4];
    AccountChoice choice1f0;
    void ResetAccountCreationChoices();
};

}

// FUNCTION: 0x006194E0
void GUI::GUILogin::ResetAccountCreationChoices() {
    choice188.Reset(0);
    choice198.Reset(0);
    choice1a8.Reset(0);
    choice1e0.Reset(0);
    choice1f0.Reset(0);
}
