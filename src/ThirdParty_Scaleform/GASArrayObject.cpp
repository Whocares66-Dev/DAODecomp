
struct GASArrayObjectRefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Text
{
    GASArrayObjectRefObj *ref;
};
struct GASValue
{
    unsigned char type;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00983360();
    Text *FUN_00983980(Text *, void *, int, GASValue *);
};
struct GASArrayObjectState
{
    char pad[0x18];
    void *context;
    int count;
    GASValue *FUN_00983430(unsigned);
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(void *, Text *, void *);
};
// Converts each argument to a reference and passes it to the interface.

class GASArrayObjectRef
{
  public:
    unsigned char type;
    double FUN_00983A20(int *);
    void FUN_00983360();
    void FUN_00983480(GASArrayObjectRef *);
};
class GASObject
{
  public:
    bool FUN_0099AE60(int, GASObject *, GASArrayObjectRef *);
    char pad0[0x10];
    Interface iface;
    char pad14[0x10];
    GASArrayObjectRef **unk24;
    int unk28;
};
class GASArrayObject : public GASObject
{
  public:
    void InitArray(GASArrayObjectState *args);
    bool FUN_009B61B0(int, GASArrayObjectRef *, GASArrayObjectRef *);
};
// Reads an indexed array value or delegates to the base object.

// From src/ThirdParty_Scaleform/0x009B5E20_FUN_009B5E20.cpp
// FUNCTION: 0x009B5E20
void GASArrayObject::InitArray(GASArrayObjectState *args)
{
    GASValue value;
    value.type = 0;
    Text text;
    GASArrayObjectState *state = args;
    bool flag;
    for (int i = 0; i < state->count; ++i)
    {
        if (value.type >= 5)
            value.FUN_00983360();
        value.type = 4;
        value.unk4 = i;
        flag = false;
        iface.f4(state->context, value.FUN_00983980(&text, state->context, -1, state->FUN_00983430(i)), &flag);
        GASArrayObjectRefObj *ref = text.ref;
        ref->refs += -1;
        if (ref->refs == 0)
            ref->FUN_009802B0();
    }
    if (value.type >= 5)
        value.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009B61B0_FUN_009B61B0.cpp
// FUNCTION: 0x009B61B0
bool GASArrayObject::FUN_009B61B0(int context, GASArrayObjectRef *key, GASArrayObjectRef *out)
{
    if (key->type == 3 || key->type == 4)
    {
        int index = (int)key->FUN_00983A20((int *)context);
        if (index >= 0)
        {
            if (index < unk28 && unk24[index])
                out->FUN_00983480(unk24[index]);
            else
            {
                out->FUN_00983360();
                out->type = 0;
            }
            return true;
        }
    }
    return GASObject::FUN_0099AE60(context, (GASObject *)key, out);
}
