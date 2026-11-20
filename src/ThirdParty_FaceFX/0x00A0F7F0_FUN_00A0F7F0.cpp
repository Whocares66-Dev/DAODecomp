// Candidate for 0x00A0F7F0 FUN_00A0F7F0. Check: python tools/daocheck.py <this file>

// Member at +0x18: constructed by 0x00A0F720.
struct Sub18 {
    Sub18();
};

// First base at +0: three words, zeroed by an inline constructor; it has a destructor.
struct BaseA {
    int unk0, unk4, unk8;
    BaseA() : unk0(0), unk4(0), unk8(0) {}
    ~BaseA();
};

// Second base at +0xc: three words, zeroed by an inline constructor; it has a destructor.
struct BaseB {
    int unkC, unk10, unk14;
    BaseB() : unkC(0), unk10(0), unk14(0) {}
    ~BaseB();
};

struct Obj : BaseA, BaseB {
    Sub18 sub;
    Obj();
};

// FUNCTION: 0x00A0F7F0
Obj::Obj() : BaseA(), BaseB(), sub() {
}
