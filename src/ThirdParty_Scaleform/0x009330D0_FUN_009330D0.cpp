class RefObj
{
  public:
    int unk0, unk4, unk8, unkC;
    void FUN_009802B0();
};
__forceinline void release(RefObj *p)
{
    --p->unkC;
    if (p->unkC == 0)
        p->FUN_009802B0();
}
class Result
{
  public:
    void FUN_009AF200(int);
    int unk0, unk4;
    struct Vtable
    {
        int unk0;
        void(__fastcall *finish)(Result *, int);
    } *unk8;
};
class Registry
{
  public:
    virtual void a();
    virtual void b();
    virtual void c();
    virtual Result *get(int);
};
class Owner
{
  public:
    char pad[16];
    Registry registry;
};
__forceinline Result *lookup(Registry *r)
{
    return r->get(0x1a);
}
class Provider
{
  public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual Owner *get();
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
char *__fastcall FUN_00983430(State *, void *, unsigned);
class Value
{
  public:
    void FUN_00983980(RefObj **, Block *, int);
};
void __stdcall FUN_009AF200(int);
// Looks up a registry entry and passes it the current value.
// FUNCTION: 0x009330D0
void FUN_009330D0(State *state)
{
    if (state->count >= 1)
    {
        Result *result = lookup(&state->block->provider->get()->registry);
        if (result)
        {
            RefObj *obj;
            ((Value *)FUN_00983430(state, &obj, 0))->FUN_00983980(&obj, state->block, -1);
            result->FUN_009AF200(obj->unk0);
            release(obj);
            result->unk8->finish(result, 0);
        }
    }
}
