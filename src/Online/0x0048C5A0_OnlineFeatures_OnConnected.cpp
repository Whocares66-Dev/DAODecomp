// Candidate for 0x0048C5A0 OnlineFeatures::OnConnected.

class SubA {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int flag);
};

class SubB {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int flag);
};

class OnlineFeatures {
public:
    void OnConnected();
    void Login();
    void BeginAccountCreationFlow();
private:
    char pad0[0x74];
    SubA subA;
    char pad1[0x84 - 0x78];
    SubB subB;
    char pad2[0xDC - 0x88];
    unsigned char unkDC;
    unsigned char unkDD;
    unsigned char unkDE;
    unsigned char unkDF;
    unsigned char unkE0;
    unsigned char unkE1;
    unsigned char unkE2;
    unsigned char unkE3;
    unsigned char unkE4;
    unsigned char unkE5;
    unsigned char unkE6;
    unsigned char unkE7;
    unsigned int unkE8;
    unsigned char unkEC;
};

// FUNCTION: 0x0048C5A0
void OnlineFeatures::OnConnected()
{
    unkDC = 1;
    unkEC = 0;
    unkE8 = 0;
    subB.vf54(1);
    subA.vf54(0);
    if (unkE3 == 1) {
        Login();
    }
    if (unkE5 != 0) {
        unkE5 = 0;
        BeginAccountCreationFlow();
    }
}
