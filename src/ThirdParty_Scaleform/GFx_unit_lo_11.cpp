struct RefObj
{
    void *unk0;
    void *unk4;
    void *unk8;
    int unkC;
    void FUN_009802B0();
};
struct State;
struct Block;
struct Value
{
    RefObj *ref;
};
struct Entry
{
    Value *FUN_00983980(RefObj **, Block *, int);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
struct Target;
struct Manager
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Target *v3(int);
};
struct Owner
{
    char pad[16];
    Manager manager;
};
struct Provider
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
    virtual Owner *v16();
};
struct Block
{
    char pad[0x74];
    Provider *provider;
};
struct State
{
    char pad[0x18];
    Block *block;
    int count;
};
struct Target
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
    virtual void v16();
    virtual void v17(Owner *, void *, void *);
    void *unk4;
    struct Release
    {
        void *unk0;
        void(__fastcall *release)(Target *, int);
    } *unk8;
};
// Applies two string values to a target obtained from the current state.
// From src/ThirdParty_Scaleform/0x00932500_FUN_00932500.cpp
// FUNCTION: 0x00932500
void FUN_00932500(State *state)
{
    if (state->count >= 2)
    {
        Owner *owner = state->block->provider->v16();
        Target *target = owner->manager.v3(26);
        if (target)
        {
            {
                RefObj *a;
                RefObj *b;
                void *second = ((Entry *)FUN_00983430(state, &a, 1))->FUN_00983980(&a, state->block, -1)->ref->unk0;
                Value *value = ((Entry *)FUN_00983430(state, &b, 0))->FUN_00983980(&b, state->block, -1);
                target->v17(owner, value->ref->unk0, second);
                RefObj *rb = b;
                rb->unkC += -1;
                if (rb->unkC == 0)
                    rb->FUN_009802B0();
                RefObj *ra = a;
                ra->unkC += -1;
                if (ra->unkC == 0)
                    ra->FUN_009802B0();
            }
            target->unk8->release(target, 0);
        }
    }
}

// Destructs a shape base; when bit 0 of the flag argument is set, frees the
// object through GMemory.
class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

class GFxShapeBase
{
  public:
    ~GFxShapeBase();
    GFxShapeBase *vfunction1(unsigned char flags);
};

// From src/ThirdParty_Scaleform/0x00949710_FUN_00949710.cpp
// FUNCTION: 0x00949710
GFxShapeBase *GFxShapeBase::vfunction1(unsigned char flags)
{
    this->GFxShapeBase::~GFxShapeBase();
    if (flags & 1)
    {
        GMemory::Free(this);
    }
    return this;
}
