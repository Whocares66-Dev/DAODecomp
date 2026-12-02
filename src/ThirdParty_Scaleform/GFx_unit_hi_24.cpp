namespace GMemory
{
void __stdcall Free(void *ptr);
}

struct Item;
struct ItemOps
{
    void(__thiscall *f0)(Item *);
    void(__fastcall *f1)(Item *, int);
};
struct Item
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Dispatch(int a, int b, int c);
    int unk4;
    ItemOps *ops;
};
struct Ref
{
    int refs;
    char flag;
};
struct Entry
{
    Ref *ref;
    Item *obj;
};

struct Holder
{
    char pad[0x67c];
    Entry *entries;
    unsigned count;
    void Run(short a, int b, int c);
};

struct Object;
struct Ops
{
    void(__thiscall *first)(Object *);
    void(__fastcall *second)(Object *, int);
};
struct Object
{
    void **vtable;
    int unk4;
    Ops *unk8;
};
struct Source;
struct Value
{
    void FUN_00983360();
};
struct Target
{
    void FUN_00983EA0(Source *);
    char unk0;
};
struct State
{
    int unk0;
    Target *unk4;
    char pad8[16];
    char *unk18;
    int unk1C;
};
struct Context
{
    void FUN_009535A0(Object *);
};
struct ScaleformContext
{
    void FUN_00953480();
};
Object **__fastcall FUN_009AE9F0(Context *, void *, Object **);
bool __fastcall FUN_00982F20(char *, void *, char *);
char *__fastcall FUN_00983430(State *, void *, unsigned);

Context *__fastcall FUN_00930D10(char *);
void __fastcall FUN_00951270(Context *);
