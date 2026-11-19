namespace std {
class wstring {
public:
    int pad[5];
    ~wstring();
};
}

namespace GUI {

class EmailSink {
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
    virtual void SetText(const std::wstring& s);
};

class GUILogin {
public:
    int pad0[0x110 / 4];
    EmailSink sink;
    void SetEmail(std::wstring email, int a, int b);
};

}

// FUNCTION: 0x00619340
void GUI::GUILogin::SetEmail(std::wstring email, int a, int b) {
    sink.SetText(email);
}
