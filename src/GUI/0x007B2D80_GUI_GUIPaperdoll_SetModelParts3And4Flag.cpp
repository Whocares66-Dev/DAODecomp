// Candidate for 0x007B2D80 GUI::GUIPaperdoll::SetModelParts3And4Flag.

class Stub {
public:
    void* GetAddress_0xC();
};

class Weapon {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38();
    virtual void SetEnabledA(int v);   // slot 39 (+0x9c)
    virtual void SetEnabledB(int v);   // slot 40 (+0xa0)
};

class AnimBaseWield {
public:
    char pad0[0x10];
    unsigned char flags;
    Weapon* GetWeapon(int index);
};

class AnimHolder {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual AnimBaseWield* GetAnim();
};

class SmartHolder {
public:
    char pad0[0x70];
    AnimHolder holder;
};

namespace GUI {
class GUIPaperdoll {
public:
    void SetModelParts3And4Flag(bool flag);
    char pad0[0x5C];
};
}

// FUNCTION: 0x007B2D80
void GUI::GUIPaperdoll::SetModelParts3And4Flag(bool flag)
{
    Stub* s = (Stub*)((char*)this + 0x5C);
    int* piVar1 = (int*)s->GetAddress_0xC();
    SmartHolder* o = (SmartHolder*)*piVar1;
    AnimBaseWield* w = o->holder.GetAnim();
    if (w != 0 && (w->flags & 2) != 0) {
        for (int i = 3; i < 5; ++i) {
            Weapon* x = w->GetWeapon(i);
            if (x != 0) {
                if (flag)
                    x->SetEnabledA(1);
                else
                    x->SetEnabledB(1);
            }
        }
    }
}
