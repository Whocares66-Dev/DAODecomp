namespace GMemory
{
void __stdcall Free(void *);
}
struct Value
{
    union {
        unsigned char type;
        int typeword;
    };
    int data;
    int more[2];
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
void __fastcall FUN_00983480(Value *, void *, const Value *);
struct GFxArrayData
{
    Value *data;
    unsigned size, capacity;
    void FUN_00924320(unsigned);
};
struct Tail
{
    void FUN_00924FF0(const Tail &);
};
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct ActionRef
{
    int unk0, unk4;
    struct Dispatch
    {
        void *unk0;
        void(__fastcall *release)(ActionRef *, unsigned);
    } *unk8;
};
void FUN_0092B280();
struct Action
{
    int unk0, type;
    FUN_0097B320_t *volatile pair;
    ActionRef *volatile ref;
    char pad[0x1c];
    void (*volatile callback)();
    Tail tail;
};
struct GFxMovieRoot
{
    Action *InsertEmptyAction(int);
};
struct Root
{
    char pad[0xa18];
    GFxMovieRoot actions;
};
struct Flags
{
    int pad[25];
    volatile unsigned char bits;
    __forceinline bool IsEnabled() const
    {
        bool r = bits & 1;
        return r;
    }
    __forceinline bool IsAllowed() const
    {
        bool r = (unsigned char)(bits >> 1) & 1;
        return r;
    }
};
struct Data
{
    char pad[0x11c];
    Flags *flags;
};
struct GFxEditTextCharacter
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
    virtual Root *f16();
    char pad[0x98];
    Data *data;
    FUN_0097B320_t *FUN_0097DC20();
    bool FUN_0092DF90(int);
};
// Queues an action with two values when the character permits it.
// FUNCTION: 0x0092DF90
bool GFxEditTextCharacter::FUN_0092DF90(int arg)
{
    Root *root = f16();
    if (root)
    {
        Flags *flags = data->flags;
        if (flags && (!flags->IsEnabled() || flags->IsAllowed()))
        {
            GFxArrayData arr = {0, 0, 0};
            Value v;
            v.type = 4;
            v.data = 2;
            arr.FUN_00924320(1);
            arr.data->FUN_00983480(&v);
            if (v.type >= 5)
                v.FUN_00983360();
            unsigned n = arr.size + 1;
            v.type = 4;
            v.data = arg;
            arr.FUN_00924320(n);
            arr.data[n - 1].FUN_00983480(&v);
            if (v.type >= 5)
                v.FUN_00983360();
            Action *a = root->actions.InsertEmptyAction(4);
            a->type = 4;
            FUN_0097B320_t *p = FUN_0097DC20();
            if (p)
                ++p->refs;
            FUN_0097B320_t *old = a->pair;
            if (old && --old->refs <= 0)
            {
                old->ReleasePair();
                GMemory::Free(old);
            }
            a->pair = p;
            ActionRef *ref = a->ref;
            if (ref)
                ref->unk8->release(ref, 0);
            a->ref = 0;
            a->callback = FUN_0092B280;
            a->tail.FUN_00924FF0((const Tail &)arr);
            arr.FUN_00924320(0);
            if (arr.data)
                GMemory::Free(arr.data);
        }
    }
    return true;
}
