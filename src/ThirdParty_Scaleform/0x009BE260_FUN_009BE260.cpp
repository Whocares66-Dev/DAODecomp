#include <string.h>
struct Input
{
    virtual int f00();
    virtual int f04();
    virtual int f08();
    virtual int f0c();
    virtual int f10();
    virtual int f14();
    virtual int f18();
    virtual int f1c();
    virtual int f20();
    virtual int f24();
    virtual int f28();
    virtual int f2c();
    virtual int f30();
    virtual int f34();
    virtual int f38();
    virtual int f3c();
    virtual int f40();
    virtual int f44();
    virtual int f48();
    virtual int f4c();
    virtual int f50();
    virtual int f54();
    virtual int f58();
    virtual int f5c();
    virtual int f60();
    virtual int f64();
    virtual int f68();
    virtual int f6c();
    virtual int f70();
    virtual int f74();
    virtual int f78();
    virtual int f7c();
    virtual int f80();
    virtual int f84();
    virtual int f88();
    virtual int f8c();
    virtual int f90();
    virtual int f94();
};
struct Object
{
    char pad[0xae4];
    unsigned char unkAE4, unkAE5, unkAE6, unkAE7;
    void FUN_00950D30(Input *);
};
struct TextRef
{
    char **text;
    bool FUN_0091F920(const char *);
};
struct RefThingCtor
{
    bool FUN_00982F20(char *);
    Input *FUN_00982CA0(char *);
};
struct Context
{
    char pad[0x78];
    struct State *state;
};
struct State
{
    char pad[0x294];
    char unk294;
};
Object *__fastcall FUN_00930D10(char *);
struct GASObject
{
    bool vfunction5(Context *, TextRef *, RefThingCtor *, int);
};
struct GASSelectionCtorFunction : GASObject
{
    bool vfunction5(Context *, TextRef *, RefThingCtor *, int);
};
// Sets selection focus properties or delegates to the base object.
// FUNCTION: 0x009BE260
bool GASSelectionCtorFunction::vfunction5(Context *context, TextRef *name, RefThingCtor *value, int flags)
{
    if (context->state->unk294 == 1)
    {
        Object *object = FUN_00930D10((char *)context);
        if (!strcmp(*name->text, "disableFocusAutoRelease"))
        {
            object->unkAE4 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (!strcmp(*name->text, "alwaysEnableArrowKeys"))
        {
            object->unkAE5 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (name->FUN_0091F920("disableFocusRolloverEvent"))
        {
            object->unkAE6 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (name->FUN_0091F920("disableFocusKeys"))
        {
            object->unkAE7 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (name->FUN_0091F920("modalClip"))
        {
            Input *input = value->FUN_00982CA0((char *)context);
            if (input && input->f94() == 2)
                object->FUN_00950D30(input);
            else
                object->FUN_00950D30(0);
            return true;
        }
    }
    return GASObject::vfunction5(context, name, value, flags);
}
