// Candidate for 0x00708C70 GUI::GUIPopupLayer::ResetPopup

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

class Widget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void SetValue(unsigned v);
};

namespace GUI {
class GUIPopupLayer {
public:
    void ResetPopup();
    char pad0[0xc0];
    Widget w0c0;
    char pad1[0xe8 - 0xc4];
    Widget w0e8;
    char pad2[0xf8 - 0xec];
    Widget w0f8;
    char pad3[0x108 - 0xfc];
    Widget w108;
    char pad4[0x130 - 0x10c];
    Widget w130;
    char pad5[0x140 - 0x134];
    Widget w140;
    char pad6[0x150 - 0x144];
    Widget w150;
    char pad7[0x178 - 0x154];
    Widget w178;
    char pad8[0x1a0 - 0x17c];
    Widget w1a0;
    char pad9[0x1c8 - 0x1a4];
    Widget w1c8;
    char pad10[0x1f0 - 0x1cc];
    Widget w1f0;
    char pad11[0x200 - 0x1f4];
    Widget w200;
    char pad12[0x210 - 0x204];
    Widget w210;
    char pad13[0x238 - 0x214];
    Widget w238;
    char pad14[0x260 - 0x23c];
    Widget w260;
    char pad15[0x288 - 0x264];
    Widget w288;
    char pad16[0x2b0 - 0x28c];
    Widget w2b0;
    char pad17[0x2d8 - 0x2b4];
    Widget w2d8;
    char pad18[0x300 - 0x2dc];
    Widget w300;
    char pad19[0x328 - 0x304];
    Widget w328;
    char pad20[0x350 - 0x32c];
    Widget w350;
    char pad21[0x360 - 0x354];
    Widget w360;
    char pad22[0x370 - 0x364];
    Widget w370;
};
}

// FUNCTION: 0x00708C70
void GUI::GUIPopupLayer::ResetPopup()
{
    {
        std::wstring t(L"");
        w0c0.SetValue((unsigned)&t);
    }
    w0e8.SetValue(0);
    w0f8.SetValue(0);
    {
        std::wstring t(L"");
        w108.SetValue((unsigned)&t);
    }
    w140.SetValue(0);
    {
        std::wstring t(L"");
        w150.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w178.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w1a0.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w1c8.SetValue((unsigned)&t);
    }
    w1f0.SetValue(0);
    w200.SetValue(0);
    {
        std::wstring t(L"");
        w210.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w238.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w260.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w288.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w2b0.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w2d8.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w300.SetValue((unsigned)&t);
    }
    {
        std::wstring t(L"");
        w328.SetValue((unsigned)&t);
    }
    w350.SetValue(0);
    w360.SetValue(0);
    w370.SetValue((unsigned)-1);
    w130.SetValue(0);
}
