namespace std {
class wstring {
public:
    wchar_t buf[16];
    wstring() {}
    ~wstring();
};
}

class LocString {
public:
    int pad[2];
    LocString(unsigned int stringId);
    void* GetText();
};

namespace GUI {

class TextSink {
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
    virtual void SetText(void* s);
};

class GUILogin {
public:
    int pad0[0x230 / 4];
    TextSink sink230;
    int pad1[(0x278 - 0x234) / 4];
    TextSink sink278;
    void ResetTOSText();
};

}

// FUNCTION: 0x00619430
void GUI::GUILogin::ResetTOSText() {
    LocString text(0x5ff2a);
    std::wstring s;
    TextSink* a = &sink230;
    a->SetText(text.GetText());
    sink278.SetText(0);
}
