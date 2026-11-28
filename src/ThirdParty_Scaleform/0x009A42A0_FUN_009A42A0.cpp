struct Log;
struct Source
{
    virtual void vf00();
    virtual void vf04();
    virtual unsigned vf08();
};
struct Value
{
    unsigned tagword;
    int pad[3];
    int FUN_00983120(Log *);
    void FUN_00983360();
    void FUN_00984280(Source *);
};
struct RefThingCtor
{
    int FUN_00983240(Log *);
};
struct Dispatch
{
    void(__fastcall *acquire)(void *);
    void(__fastcall *release)(void *, int);
};
struct Owner
{
    char pad[8];
    Dispatch *table;
    char padC[4];
    Source source;
    char pad14[0x20];
    RefThingCtor **items;
    unsigned size;
    void FUN_009B6F70(const void *);
};

struct Context
{
    char pad[0x12c];
};
struct Log
{
    char pad[0x78];
    Context *context;
};
struct Interface
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual bool f34(Context **, void *, Value *);
};
__forceinline bool invoke(Interface *iface, Context **context, Context *p, Value *value)
{
    return iface->f34(context, (char *)p + 0x12c, value);
}
// Adds a source to an object's list if it is not already present.
// FUNCTION: 0x009A42A0
bool FUN_009A42A0(Log *log, Interface *iface, Source *source)
{
    if (!iface || !source)
        return false;
    Value value;
    *(unsigned char *)&value.tagword = 0;
    if (invoke(iface, &log->context, log->context, &value))
    {
        Owner *owner = (Owner *)value.FUN_00983120(log);
        if (owner && owner->source.vf08() == 7)
        {
            owner->table->acquire(owner);
            unsigned count = owner->size;
            for (unsigned i = 0; i < count; ++i)
            {
                RefThingCtor *item = owner->items[i];
                if (item && item->FUN_00983240(log) == (int)source)
                {
                    owner->table->release(owner, 0);
                    if (*(unsigned char *)&value.tagword >= 5)
                        value.FUN_00983360();
                    return false;
                }
            }
            Value target;
            *(unsigned char *)&target.tagword = 0;
            target.FUN_00984280(source);
            owner->FUN_009B6F70(&target);
            if (*(unsigned char *)&target.tagword >= 5)
                target.FUN_00983360();
            owner->table->release(owner, 0);
        }
    }
    if (*(unsigned char *)&value.tagword >= 5)
        value.FUN_00983360();
    return true;
}
