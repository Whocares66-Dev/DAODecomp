// Candidate for 0x0072E250 GUI::GUIDeath::Close.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[5];
};
}

class LocString {
public:
    LocString();
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
    int extra[2];
};

class Helper {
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
    virtual void Slot21(const LocString& s);
};

namespace GUI {

class GUIScene {
public:
    void Close();
};

class GUIDeath : public GUIScene {
public:
    char pad0[0xc0];
    Helper GUIDeath_data;
    void Close();
};

}

// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close()
{
    GUIScene::Close();
    GUIDeath_data.Slot21(LocString());
}
