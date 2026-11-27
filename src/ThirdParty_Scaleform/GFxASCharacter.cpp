class GFxASCharacter {
    char pad0[0x90];
    void (__cdecl *unk90)(void*);
    void* unk94;
public:
    void FUN_0091FD40();
};

struct Inner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual bool Call(int a, int b, int c);
};

struct __single_inheritance Target;

struct TargetOps {
    void (Target::*Enter)();
    void (__fastcall Target::*Leave)(int);
};

struct Target {
    int unk0;
    int unk4;
    TargetOps* ops;
    int unkC;
    Inner inner;
};

struct Outer {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual Target* GetTarget();
};

struct Sub {
    char pad[4];
    bool F(int a, int b, int c);
};

// Calls the callback at +0x90 with its associated argument when present.
// FUNCTION: 0x0091FD40
void GFxASCharacter::FUN_0091FD40()
{
    if (unk90)
        unk90(unk94);
}

// FUNCTION: 0x0097BD60
bool Sub::F(int a, int b, int c)
{
    Outer* o = (Outer*)((char*)this - 0x6c);
    Target* t = o->GetTarget();
    if (t) {
        (t->*(t->ops->Enter))();
        bool r = t->inner.Call(a, b, c);
        (t->*(t->ops->Leave))(0);
        return r;
    }
    return false;
}
