// Candidate for 0x004746C0 OnlineFeatures::BeginConnect.

void* FUN_0041E260();

class ConnectTarget {
public:
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18(int arg);
};

class OnlineFeatures {
public:
    void BeginConnect();
private:
    char pad0[0xDC];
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
    char pad1[0x6EE8 - 0xED];
    int unk6EE8;
};

// FUNCTION: 0x004746C0
void OnlineFeatures::BeginConnect()
{
    if (unkDC == 0 && unkE4 == 1) {
        ConnectTarget* target = (ConnectTarget*)FUN_0041E260();
        if (target != 0) {
            int arg = unk6EE8;
            unkE8 = unkE8 + 1;
            unkE4 = 0;
            target->vfunc18(arg);
        }
    }
}
