struct Object;
struct GASValue
{
    void FUN_00984200(Object *);
    double FUN_00983A20(void *);
};
struct State;

struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct ObjectVTable
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    ObjectVTable *unk8;
    char padC[0x24];
    float values[8];
};
struct State
{
    char *FUN_00983430(unsigned);
    int unk0;
    GASValue *unk4;
    Interface *unk8;
    int unkC, unk10, unk14;
    void *unk18;
    int unk1C;
};
// Applies eight numeric arguments to an object's values.
// FUNCTION: 0x009C88C0
void FUN_009C88C0(State *s)
{
    if (s->unk8 && s->unk8->f2() == 0x12)
    {
        Object *o = s->unk8 ? (Object *)((char *)s->unk8 - 0x10) : 0;
        if (o)
            o->unk8->addref(o);
        s->unk4->FUN_00984200(o);
        if (s->unk1C > 7)
        {
            o->values[0] = ((GASValue *)s->FUN_00983430(0))->FUN_00983A20(s->unk18);
            o->values[2] = ((GASValue *)s->FUN_00983430(1))->FUN_00983A20(s->unk18);
            o->values[4] = ((GASValue *)s->FUN_00983430(2))->FUN_00983A20(s->unk18);
            o->values[6] = ((GASValue *)s->FUN_00983430(3))->FUN_00983A20(s->unk18);
            o->values[1] = ((GASValue *)s->FUN_00983430(4))->FUN_00983A20(s->unk18);
            o->values[3] = ((GASValue *)s->FUN_00983430(5))->FUN_00983A20(s->unk18);
            o->values[5] = ((GASValue *)s->FUN_00983430(6))->FUN_00983A20(s->unk18);
            o->values[7] = ((GASValue *)s->FUN_00983430(7))->FUN_00983A20(s->unk18);
        }
        if (o)
            o->unk8->release(o, 0);
    }
}
