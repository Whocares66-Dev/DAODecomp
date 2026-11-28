namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
class GASStringObject
{
  public:
    int unk0, unk4, unk8, unkC;
    struct Interface
    {
        struct VTable
        {
            int pad[12];
            void(__thiscall *call)(Interface *, void *, void *, void *, void *);
        } *vtable;
    } iface;
    int pad14[8];
    GASStringObject(int);
};
inline void *operator new(unsigned, void *p)
{
    return p;
}
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
};
class Input;
__forceinline void *initflag(Input **p)
{
    *(unsigned char *)p = 0;
    return p;
}
__forceinline void *initvalue(Value *p)
{
    p->type = 10;
    return p;
}
struct Input
{
    int pad[30];
    char *unk78;
};
// Allocates a string object and initializes it through its interface.
// FUNCTION: 0x009B5700
GASStringObject *__stdcall FUN_009B5700(Input *input)
{
    GASStringObject *p = (GASStringObject *)GMemory::Alloc(0x34);
    Input *__restrict saved = input;
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        p = new (p) GASStringObject((int)saved);
    }
    else
        p = 0;
    Value value;
    GASStringObject::Interface::VTable *__restrict vt = p->iface.vtable;
    initflag(&input);
    initvalue(&value);
    vt->call(&p->iface, &saved->unk78, saved->unk78 + 0x238, &value, &input);
    if (value.type >= 5)
        value.FUN_00983360();
    return p;
}
