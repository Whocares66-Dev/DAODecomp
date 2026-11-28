struct EventKey
{
    int type, data;
    unsigned short key;
    unsigned char mod;
    signed char code;
    unsigned char flag;
};
struct Ref
{
    void *pad[2];
    struct RefV *vt;
};
struct RefV
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct State
{
    int *p;
};
struct GASValue
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int data0, data1, data2;
    GASValue *FUN_00983020(State *, unsigned);
    void FUN_00983360();
};
struct RefObj
{
    int name;
    int pad[2];
    int refs;
    int pad2;
    unsigned count;
    void FUN_009802B0();
};
struct ScaleformTable
{
    char pad[0x294];
    char mode;
};
struct GFxHolder;
struct Holder
{
    void Run(short, int, int);
};
struct Context
{
    char pad[0x9d0];
    Holder *holder;
};
Context *__fastcall FUN_00930D10(GFxHolder *);
RefObj **__fastcall FUN_00930FB0(EventKey *, void *, RefObj **, ScaleformTable **);
void __fastcall FUN_00980BF0(State *);
void FUN_00933C70(GFxHolder *, const char *, ...);
bool FUN_00934040(GASValue *, GASValue *, void *, GFxHolder *, int, int, int);
void FUN_009351F0(GASValue *, void *, void *, GFxHolder *);
struct GFxHolder
{
    char pad[8];
    int *top;
    int *base;
    char pad10[12];
    int index;
    char pad20[0x54];
    Ref *ref;
    ScaleformTable *table;
    bool GetFlag();
    void FUN_00926F20(GASValue *);
    void FUN_00936CD0(unsigned);
};
struct GFxASCharacter;
struct CharacterPart
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual bool f13(ScaleformTable **, RefObj **, GASValue *);
};
struct GFxASCharacter
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual GFxHolder *f23();
    int pad4;
    char pad8[4];
    int padC[24];
    CharacterPart part;
    bool FUN_0097DF70(EventKey *);
    bool FUN_0097E030(GFxHolder *, EventKey *);
    bool FUN_0097E340(EventKey *);
};
// Executes the event associated with the supplied key.
// FUNCTION: 0x0097E340
bool GFxASCharacter::FUN_0097E340(EventKey *key)
{
    GFxASCharacter *self = this;
    if (self)
        ((Ref *)self)->vt->add((Ref *)self);
    GFxHolder *holder = f23();
    Ref *ref = holder->ref;
    if (ref)
        ref->vt->add(ref);
    if (key->type == 0x40 || key->type == 0x80)
    {
        Context *c = FUN_00930D10(holder);
        if (c)
            c->holder->Run(key->key, key->mod, key->data);
    }
    int result = 0;
    GASValue temp;
    GASValue value;
    value.type = 0;
    if (FUN_0097DF70(key) && !key->flag)
    {
        FUN_0097E030(holder, key);
        result = 1;
    }
    RefObj *obj;
    FUN_00930FB0(key, &obj, &obj, &holder->table);
    if (obj->count > 0 && part.f13(&holder->table, &obj, &value) && value.type != 1)
    {
        if (holder->table->mode == 1)
        {
            unsigned count = 0;
            bool ok = true;
            if (key->flag)
            {
                value.FUN_00983020((State *)&temp, (unsigned)holder);
                if (((State *)&temp)->p &&
                    (*(int(__thiscall **)(int *))(*(int *)((State *)&temp)->p + 0x34))(((State *)&temp)->p) < 2)
                    ok = false;
                FUN_00980BF0((State *)&temp);
            }
            if (ok)
            {
                ++result;
                if (holder->GetFlag())
                {
                    GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                    FUN_00933C70(holder, "\n!!! ExecuteEvent started '%s' = %p\n", obj->name, *(int *)p);
                    FUN_00980BF0((State *)&temp);
                }
                if (key->type == 0x2000 || key->type == 0x4000 || key->type == 0x8000 || key->type == 0x10000)
                {
                    temp.type = 4;
                    temp.data0 = key->flag;
                    holder->FUN_00926F20(&temp);
                    if (temp.type >= 5)
                        temp.FUN_00983360();
                    count = 1;
                }
                if (key->code >= 0 || count > 0)
                {
                    temp.type = 4;
                    temp.data0 = key->code;
                    holder->FUN_00926F20(&temp);
                    if (temp.type >= 5)
                        temp.FUN_00983360();
                    ++count;
                }
                FUN_00934040(&value, 0, &self->part, holder, count,
                             (((char *)holder->top - (char *)holder->base) >> 4) - 32 + holder->index * 32, obj->name);
                if (count > 0)
                    ((GFxHolder *)((char *)holder + 8))->FUN_00936CD0(count);
                if (holder->GetFlag())
                {
                    GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                    FUN_00933C70(holder, "!!! ExecuteEvent finished '%s' = %p\n\n", obj->name, *(int *)p);
                    FUN_00980BF0((State *)&temp);
                }
            }
        }
        else if (!key->flag)
        {
            ++result;
            if (holder->GetFlag())
            {
                GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                FUN_00933C70(holder, "\n!!! ExecuteEvent started '%s' = %p\n", obj->name, *(int *)p);
                FUN_00980BF0((State *)&temp);
            }
            FUN_009351F0(&value, 0, &self->part, holder);
            if (holder->GetFlag())
            {
                GASValue *p = value.FUN_00983020((State *)&temp, (unsigned)holder);
                FUN_00933C70(holder, "!!! ExecuteEvent finished '%s' = %p\n\n", obj->name, *(int *)p);
                FUN_00980BF0((State *)&temp);
            }
        }
    }
    bool answer = result != 0;
    RefObj *o = obj;
    --o->refs;
    if (o->refs == 0)
        o->FUN_009802B0();
    if (value.type >= 5)
        value.FUN_00983360();
    if (ref)
        ref->vt->release(ref, 0);
    ((Ref *)self)->vt->release((Ref *)self, 0);
    return answer;
}
