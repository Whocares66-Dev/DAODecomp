namespace std {
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    int size;
    int res;
    wstring();
    void FUN_004C3F90(unsigned int n);
    ~wstring();
};
}

class GUIText {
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

class GUIToggle {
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
    virtual void SetOn(int on);
};

namespace GUTF8Util {
    int __stdcall GetLength(const char* utf8, int bytes);
    void __stdcall DecodeString(unsigned short* dst, const char* utf8, int bytes);
}

namespace GUI {

class GUILogin {
public:
    int pad0[0x230 / 4];
    GUIText text230;
    int pad1[(0x278 - 0x234) / 4];
    GUIToggle toggle278;
    void SetTOSText(void* text);
};

}

// FUNCTION: 0x0061B760
void GUI::GUILogin::SetTOSText(void* text) {
    int len = GUTF8Util::GetLength((const char*)text, -1);
    std::wstring s;
    s.FUN_004C3F90(len);
    unsigned short* dst = *(unsigned short**)&s.buf;
    if ((unsigned int)s.res < 8u) dst = (unsigned short*)s.buf;
    GUTF8Util::DecodeString(dst, (const char*)text, -1);
    text230.SetText(s);
    toggle278.SetOn(1);
}
