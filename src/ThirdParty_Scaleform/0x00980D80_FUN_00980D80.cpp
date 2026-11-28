struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0;
    int unk4;
    Dispatch *unk8;
};
struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};

void __fastcall FUN_00980BF0(State *state);

struct FUN_00980D20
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
    virtual void v12(int **, void *, void *, unsigned char *);
    virtual void v13();
    virtual void v14();
    virtual void v15(int **a, int *b);
    void Run(int **param1, int *param2);
};

struct Sub
{
    void FUN_00931810(State *out, int **a);
};
struct Arg2
{
    char pad[0x10];
    Sub sub;
};

struct Wrap
{
    char pad[0x10];
    FUN_00980D20 member;
    void Do(int **p1, Arg2 *p2);
};

// Calls a virtual on the member, collects state and runs it, then releases.
// FUNCTION: 0x00980D80
void Wrap::Do(int **p1, Arg2 *p2)
{
    State st;
    member.v15(p1, (int *)p2);
    p2->sub.FUN_00931810(&st, p1);
    if (st.unk0)
        member.Run(p1, (int *)&st);
    FUN_00980BF0(&st);
}
