struct GFxEditTextCharacter;
struct Value
{
    unsigned char type;
    int data;
    int extra1, extra2;
    void FUN_00983360();
};
struct Tail
{
    int a, b, c;
    void FUN_00924FF0(const Tail &);
    void FUN_00926EA0();
    void FUN_00926260(const void *);
};
struct Ref
{
    int count;
    void FUN_0097B320();
};
namespace GMemory
{
void __stdcall Free(void *);
}
struct Action
{
    int unk0, type;
    Ref *volatile ref;
    void *volatile unkC;
    char pad[0x1c];
    void (*volatile callback)();
    Tail tail;
};
void FUN_0092B280();
struct GFxMovieRoot
{
    Action *InsertEmptyAction(int);
};
struct Root
{
    char pad[0xa18];
    GFxMovieRoot actions;
    bool FUN_0092B830(GFxEditTextCharacter *);
};
struct Data
{
    char pad[0x11c];
    int unk11C;
};
struct Event
{
    int type;
    int unk4;
    short key;
    char padA[3];
    unsigned char unkD;
};
struct GFxEditTextCharacter
{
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
    virtual Root *v16();
    char pad[0x98];
    Data *data;
    unsigned char FUN_00920730();
    unsigned char FUN_0092ABE0();
    Ref *FUN_0097DC20();
    bool FUN_0092DDF0(Event *, unsigned *);
};
// Handles a keyboard event and queues an action.
// FUNCTION: 0x0092DDF0
bool GFxEditTextCharacter::FUN_0092DDF0(Event *event, unsigned *flags)
{
    if (!(*flags & 0x20))
    {
        Root *root = v16();
        if (root && root->FUN_0092B830(this))
        {
            int type = event->type;
            if (type == 0x40 || type == 0x80)
            {
                if (data->unk11C && (!FUN_00920730() || FUN_0092ABE0()))
                {
                    int key = event->key;
                    Tail args = {0, 0, 0};
                    key |= (event->unkD << 16);
                    Value v;
                    v.type = 4;
                    if (type == 0x40)
                    {
                        v.data = 0;
                        args.FUN_00926260(&v);
                    }
                    else
                    {
                        v.data = 1;
                        args.FUN_00926260(&v);
                    }
                    if (v.type >= 5)
                        v.FUN_00983360();
                    v.type = 4;
                    v.data = key;
                    args.FUN_00926260(&v);
                    if (v.type >= 5)
                        v.FUN_00983360();
                    Action *a = root->actions.InsertEmptyAction(4);
                    a->type = 4;
                    Ref *ref = FUN_0097DC20();
                    if (ref)
                        ++ref->count;
                    Ref *old = a->ref;
                    if (old && --old->count <= 0)
                    {
                        old->FUN_0097B320();
                        GMemory::Free(old);
                    }
                    a->ref = ref;
                    void *obj = a->unkC;
                    if (obj)
                    {
                        typedef void(__fastcall * Release)(void *, int);
                        Release f = (*(Release **)((char *)obj + 8))[1];
                        f(obj, 0);
                    }
                    a->unkC = 0;
                    a->callback = FUN_0092B280;
                    a->tail.FUN_00924FF0(args);
                    args.FUN_00926EA0();
                }
                *flags |= 0x20;
                return true;
            }
        }
    }
    return false;
}
