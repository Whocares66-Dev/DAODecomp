// Candidate for 0x007202B0 GUI::GUIItemExamine::Clone.

namespace GUI {

class SubObject {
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
    virtual void Slot21(int arg);
};

class GUIItemExamine {
public:
    GUIItemExamine(const GUIItemExamine& other);
    GUIItemExamine* Clone();
    int pad0[0xc0 / 4];
    SubObject sub0xC0;
    int pad1[(0xe8 - 0xc4) / 4];
    SubObject sub0xE8;
    int pad2[(0xf8 - 0xec) / 4];
    SubObject sub0xF8;
    int pad3[(0x108 - 0xfc) / 4];
};

}

// FUNCTION: 0x007202B0
GUI::GUIItemExamine* GUI::GUIItemExamine::Clone()
{
    return new GUIItemExamine(*this);
}
