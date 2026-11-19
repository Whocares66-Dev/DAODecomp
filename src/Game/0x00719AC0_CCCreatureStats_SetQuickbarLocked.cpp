class CreatureAbilities {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void SetQuickbarLocked(unsigned char locked);
};

class CCCreatureStats {
public:
    int pad0[0x1b4 / 4];
    CreatureAbilities* creatureAbilities;
    void SetQuickbarLocked(unsigned char locked);
};

// FUNCTION: 0x00719AC0
void CCCreatureStats::SetQuickbarLocked(unsigned char locked) {
    if (creatureAbilities) {
        creatureAbilities->SetQuickbarLocked(locked);
    }
}
