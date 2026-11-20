namespace Fesl {
class FeslDate {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    unsigned char unk4;
    unsigned char unk5;
    unsigned short unk6;
    FeslDate();
};
}

// FUNCTION: 0x0041D4F0
Fesl::FeslDate::FeslDate() : unk4(1), unk5(1), unk6(0x7b2) {}
