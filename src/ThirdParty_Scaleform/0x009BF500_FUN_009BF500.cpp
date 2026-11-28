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
