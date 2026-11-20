class GFxCharacterTarget {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void Forward();
};

class GFxCharacter {
public:
    char pad0[0x24];
    GFxCharacterTarget* target;
    void vfunction20();
};

// FUNCTION: 0x0091FBD0
void GFxCharacter::vfunction20() {
    target->Forward();
}
