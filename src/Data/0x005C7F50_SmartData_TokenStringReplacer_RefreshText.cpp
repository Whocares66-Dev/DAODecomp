namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(const wchar_t* s);
};
}

namespace SmartData {
extern int g_nullAttribute;

class IAttribute {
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
    virtual void Slot11(void* p);
};

class TokenStringReplacer {
public:
    virtual void OnNotified(void* attribute);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~TokenStringReplacer();
    virtual void UpdateValue();
    virtual void OnTokenChanged(void* a);

    int pad0[11];
    unsigned short unk30;
    unsigned char unk32;
    unsigned char pad33;
    IAttribute* finalAttribute;
    int pad38[3];
    ECBase::ECString text44;

    void RefreshText();
};
}

// FUNCTION: 0x005C7F50
void SmartData::TokenStringReplacer::RefreshText()
{
    if (finalAttribute != 0 && finalAttribute != (IAttribute*)&g_nullAttribute) {
        finalAttribute->Slot11(&text44);
        OnTokenChanged(&text44);
        return;
    }
    text44.Assign(L"");
    OnTokenChanged(&text44);
}
