struct ScaleformObject;
struct ScaleformObjectOps {
    void (__thiscall *op0)(ScaleformObject*);
    void (__fastcall *op1)(ScaleformObject*, int);
};
struct ScaleformObject {
    int unk0;
    int unk4;
    ScaleformObjectOps* ops;
    char pad0C[0x10];
    void FUN_00999770(int param);
};
struct Inner {
    char pad[0x1c];
    ScaleformObject* obj;
};
struct Owner {
    char pad[0x11c];
    Inner* inner;
};
struct Target {
    char pad[0x9ca];
    char flag;
};
struct GFxEditTextCharacter {
    char pad[0x98];
    Owner* owner;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual Target* vfunction17();
    void FUN_00922290(int param);
};

// FUNCTION: 0x00922290
void GFxEditTextCharacter::FUN_00922290(int param)
{
    Inner* inner = owner->inner;
    if (inner) {
        ScaleformObject* o = inner->obj;
        if (o) {
            o->ops->op0(o);
            o->FUN_00999770(param);
            Target* t = vfunction17();
            if (t)
                t->flag = 1;
            o->ops->op1(o, 0);
        }
    }
}
