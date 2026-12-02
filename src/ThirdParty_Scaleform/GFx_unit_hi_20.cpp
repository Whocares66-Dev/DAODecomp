#pragma pack(push, 4)
inline void *operator new(unsigned, void *p)
{
    return p;
}
struct GMemory
{
    static void *__stdcall Alloc(unsigned);
};
struct Object;
struct GASValue
{
    int type;
    int pad;
    volatile double number;
    void FUN_00984200(Object *);
};
struct RCPtr
{
    int *p;
};
struct FUN_0094F470_t
{
    char pad[0x1c];
    GASValue value;
    FUN_0094F470_t(int, const RCPtr &, int, bool, char);
};
struct Movie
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
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual int f5c();
};
struct LookupData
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
    virtual void Set(const char *, GASValue *, int);
    virtual bool Get(GASValue *, const char *);
    Movie *FUN_0094E080(int);
    void FUN_00954470(FUN_0094F470_t *);
};
struct Context
{
    LookupData *lookup;
    char pad[12];
    RCPtr ptr;
};
struct FUN_009AED90_t
{
    char pad[20];
    Context *context;
    bool FUN_009AED90();
};
namespace
{
struct StatusWindowLoader
{
    int unk0;
    int unk4;
    struct Dispatch
    {
        void *a;
        void(__fastcall *release)(StatusWindowLoader *, int);
    } *unk8;
    char pad[48];
    StatusWindowLoader(int, int *, int);
};
} // namespace

#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    char pad[3];
    double number;
    void FUN_00983360();
    double FUN_00983A20(void *);
};
struct State
{
    Value *FUN_00983430(unsigned);
    char pad[4];
    Value *result;
    char pad8[16];
    void *context;
    int count;
};
#pragma pack(pop)
struct Entry
{
    char pad[24];
    unsigned value;
    char rest[20];
};
struct Object
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual unsigned f49();
    char pad[0x8f4];
    Entry entries[4];
};
Object *__fastcall FUN_00930D10(void *);
Value *__fastcall FUN_00983430(State *, void *, unsigned);
// Clears the result and writes the selected entry's value when the index is
// valid.
// From src/ThirdParty_Scaleform/0x009BF500_FUN_009BF500.cpp
// FUNCTION: 0x009BF500
void FUN_009BF500(State *state)
{
    Value *result = state->result;
    result->FUN_00983360();
    result->type = 0;
    Object *object = FUN_00930D10(state->context);
    unsigned index = 0;
    if (state->count > 0)
        index = (unsigned)state->FUN_00983430(0)->FUN_00983A20(state->context);
    if (index < object->f49())
    {
        Entry *entry;
        if (index >= 4)
            entry = 0;
        else
            entry = &object->entries[index];
        result = state->result;
        unsigned value = entry->value;
        if (result->type >= 5)
            result->FUN_00983360();
        result->type = 3;
        result->number = (double)value;
    }
}
