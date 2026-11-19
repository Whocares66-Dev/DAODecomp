// Candidate for 0x00709280 GUI::GUIPopupLayer::SetPopupData

class LocString {
public:
    void* GetText();
};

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
    void SetPopupData(void* popupData);
    char pad0[0xc0];
    Widget w0c0;
    char pad1[0xe8 - 0xc4];
    Widget w0e8;
    char pad2[0xf8 - 0xec];
    Widget w0f8;
    char pad3[0x108 - 0xfc];
    Widget w108;
    char pad4[0x210 - 0x10c];
    Widget w210;
    char pad5[0x238 - 0x214];
    Widget w238;
    char pad6[0x260 - 0x23c];
    Widget w260;
    char pad7[0x288 - 0x264];
    Widget w288;
    char pad8[0x2b0 - 0x28c];
    Widget w2b0;
    char pad9[0x2d8 - 0x2b4];
    Widget w2d8;
    char pad10[0x300 - 0x2dc];
    Widget w300;
    char pad11[0x328 - 0x304];
    Widget w328;
};
}

// FUNCTION: 0x00709280
void GUI::GUIPopupLayer::SetPopupData(void* popupData)
{
    ResetPopup();
    int count = 0;
    LocString* p = (LocString*)((char*)popupData + 0x28);
    do {
        int* t = (int*)p->GetText();
        if (t[5] == 0) break;
        count++;
        p = (LocString*)((char*)p + 0x28);
    } while (count < 4);
    w0e8.SetValue(count);
    w0c0.SetValue((unsigned)((LocString*)popupData)->GetText());
    w210.SetValue((unsigned)((LocString*)((char*)popupData + 0x28))->GetText());
    w260.SetValue((unsigned)((LocString*)((char*)popupData + 0x50))->GetText());
    w2b0.SetValue((unsigned)((LocString*)((char*)popupData + 0x78))->GetText());
    w300.SetValue((unsigned)((LocString*)((char*)popupData + 0xa0))->GetText());
    w238.SetValue((unsigned)((char*)popupData + 0xc8));
    w288.SetValue((unsigned)((char*)popupData + 0xe4));
    w2d8.SetValue((unsigned)((char*)popupData + 0x100));
    w328.SetValue((unsigned)((char*)popupData + 0x11c));
    w0f8.SetValue((unsigned)*((unsigned char*)popupData + 0x138));
    w108.SetValue((unsigned)((LocString*)((char*)popupData + 0x13c))->GetText());
}
