// Candidate for 0x0067C700 Combat::LineOfSightToPoint.

class CCArea {
public:
    bool LineOfSightRaised(float *from, float *to, unsigned int mask, float fromRaise, float toRaise, unsigned int flags);
};

class Combat {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual CCArea *GetCombatArea();
    int pad0[0x48];
};

// FUNCTION: 0x0067C700
bool __cdecl LineOfSightToPoint(Combat *obj, float *point, unsigned int ignoreId)
{
    CCArea *area = obj->GetCombatArea();
    if (area != 0) {
        return area->LineOfSightRaised((float *)((char *)obj + 0x120), point, ignoreId, 1.8f, 1.8f, 0x24);
    }
    return false;
}
