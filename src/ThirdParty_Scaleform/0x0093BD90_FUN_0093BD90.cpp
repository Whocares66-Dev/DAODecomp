namespace GMemory
{
void __stdcall Free(void *);
}
struct Object;
struct Ref;
struct Ops
{
    void(__thiscall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int a, b;
    Ops *ops;
};
struct Text
{
    int refs;
    char flag;
};
struct Entry
{
    Text *text;
    Ref *value;
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual unsigned f2();
};
struct GASValue
{
    unsigned char type;
    int data[3];
    void FUN_00984200(Object *);
    void FUN_00983EA0(void *);
    void FUN_00983360();
};
struct ContextData
{
    char pad[0x18];
    Object *unused;
    char pad2[0x110];
    int id;
    char pad3[0x160];
    int arg;
};
struct Context
{
    char pad[0x78];
    ContextData *data;
    Ref *FUN_0093ACF0(int, void *, int, int);
};
struct Owner
{
    void FUN_009B6F70(const void *);
};

void *__fastcall FUN_0099AD70(Interface *);
struct GASObject
{
    char pad[0x20];
    Entry *entries;
    char pad24[8];
    Interface **objects;
    unsigned count;
    void vfunction7(Context *, int *, GASValue *);
};
struct GASKeyAsObject : GASObject
{
    void FUN_0093BD90(Context *, int *, GASValue *);
};
__forceinline bool IsObject(unsigned t)
{
    switch (t)
    {
    case 2:
    case 3:
    case 4:
    case 5:
        return false;
    default:
        return true;
    }
}
struct Conversion
{
    Object *ptr;
};
__forceinline Conversion Convert(Interface *p)
{
    Conversion r = {(Object *)((char *)p - 16)};
    return r;
}
// Builds an object from the live entries and forwards the request to the base
// object.
// FUNCTION: 0x0093BD90
void GASKeyAsObject::FUN_0093BD90(Context *context, int *key, GASValue *out)
{
    if (context && *key == context->data->id)
    {
        ContextData *d = context->data;
        int arg = d->arg;
        Ref *result = context->FUN_0093ACF0(arg, (char *)d + 0x18, 0, -1);
        if (result)
        {
            unsigned count0 = count;
            for (unsigned i = 0; i < count0; ++i)
            {
                Entry *e = &entries[i];
                if (e->value && !e->text->flag)
                {
                    Text *text = e->text;
                    if (text && --text->refs == 0)
                        GMemory::Free(text);
                    e->text = 0;
                    e->value = 0;
                }
                Ref *v = e->value;
                if (v)
                {
                    v->ops->add(v);
                    v->ops->add(v);
                    v->ops->release(v, 0);
                    Interface *object = objects[i];
                    GASValue value;
                    value.type = 0;
                    if (IsObject(object->f2()))
                        value.FUN_00984200(Convert(object).ptr);
                    else
                        value.FUN_00983EA0(FUN_0099AD70(object));
                    ((Owner *)result)->FUN_009B6F70(&value);
                    if ((unsigned char)value.type >= 5)
                        value.FUN_00983360();
                    v->ops->release(v, 0);
                }
            }
        }
        out->FUN_00984200((Object *)result);
        if (result)
            result->ops->release(result, 0);
    }
    GASObject::vfunction7(context, key, out);
}
