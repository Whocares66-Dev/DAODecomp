// Candidate for 0x00752E20 CCItem::SetDescription. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};
}

struct TlkString {
    unsigned int strRef;
    unsigned int flags;
    std::wstring text;
    unsigned int extra;
};

class TlkStringAttribute {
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
    virtual void Set(TlkString* value);
};

class CCItem {
public:
    char pad0[0x51C];
    TlkStringAttribute description;
    void SetDescription(TlkString a1);
};

// FUNCTION: 0x00752E20
void CCItem::SetDescription(TlkString a1)
{
    description.Set(&a1);
}
