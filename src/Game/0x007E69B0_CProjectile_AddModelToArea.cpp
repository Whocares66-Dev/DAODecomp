struct AnimObj {
    virtual void vf00();
    virtual void vf04(void* value);
};

struct Base70 {
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual AnimObj* GetAnimation();
};

struct CArea {
    char pad0[0x62c];
    void* field62c;
};

struct CClientExoApp {
    void* GetControlledCreatureArea();
};
extern CClientExoApp* g_clientExoApp;

struct CProjectile {
    char pad0[0x70];
    Base70 sub70;

    bool AddModelToArea(void* area);
};

// FUNCTION: 0x007E69B0
bool CProjectile::AddModelToArea(void* area)
{
    bool result = false;
    if (area == 0) {
        area = g_clientExoApp->GetControlledCreatureArea();
    }
    AnimObj* anim = sub70.GetAnimation();
    if (area != 0 && anim != 0) {
        void* v = ((CArea*)area)->field62c;
        if (v != 0) {
            anim->vf04(v);
            result = true;
        }
    }
    return result;
}
