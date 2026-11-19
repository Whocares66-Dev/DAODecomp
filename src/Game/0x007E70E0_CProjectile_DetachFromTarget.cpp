// Candidate for 0x007E70E0 CProjectile::DetachFromTarget.

struct Obj62 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49();
    virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59();
    virtual void d60(); virtual void d61();
    virtual int SetLocation(int hook);
};

struct Mid {
    int pad0;
    Obj62* q;
};

struct AnimInfo {
    char pad0[0x18];
    Mid* p;
};

struct Holder70 {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual AnimInfo* GetAnimation();
};

struct CProjectile {
    char pad0[0x70];
    Holder70 holder;
    char pad1[0x3CD];
    bool stuckInTarget;
    int GetTargetHookNode();
    void DetachFromTarget();
};

// FUNCTION: 0x007E70E0
void CProjectile::DetachFromTarget()
{
    int hook = GetTargetHookNode();
    if (hook != 0) {
        Obj62* o = holder.GetAnimation()->p->q;
        if (o != 0)
            o->SetLocation(hook);
    }
    stuckInTarget = false;

}
