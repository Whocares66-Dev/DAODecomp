#include <stddef.h>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Log;
struct Value
{
    int FUN_00983120(Log *);
};
Value *__fastcall FUN_00982A50(Value *, void *, const Value *);
struct RefCounted
{
};
struct FUN_009B5D70
{
    int unk0;
    FUN_009B5D70(RefCounted *);
    void FUN_009B5D80();
};
bool __fastcall FUN_009B6520(int);
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    void Resize(unsigned);
    __forceinline void Append(T p)
    {
        unsigned n = size + 1;
        Resize(n);
        data[n - 1] = p;
    }
    __forceinline T &operator[](unsigned i)
    {
        return data[i];
    }
};
struct TypeInfo
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct Object : RefCounted
{
    char pad[0x10];
    TypeInfo type;
    char pad1[0x20];
    GArrayDataBase<Value *> values;
    void FUN_009B67F0(int);
    void FUN_009B6E70(Log *, Value *);
};
// Adds a value or copies the elements of an array value.
// FUNCTION: 0x009B6E70
void Object::FUN_009B6E70(Log *log, Value *value)
{
    FUN_009B5D70 guard(this);
    if (FUN_009B6520((int)this))
    {
        guard.FUN_009B5D80();
        return;
    }
    Object *other = (Object *)value->FUN_00983120(log);
    if (other && other->type.f2() == 7)
    {
        if (other->values.size)
        {
            unsigned start = values.size;
            FUN_009B67F0(start + other->values.size);
            for (unsigned i = 0; i < other->values.size; ++i)
            {
                Value *p = (Value *)GMemory::Alloc(16);
                p = p ? ((Value * (__thiscall *)(Value *, const Value *)) FUN_00982A50)(p, other->values[i]) : 0;
                values.data[start + i] = p;
            }
        }
    }
    else
    {
        Value *p = (Value *)GMemory::Alloc(16);
        p = p ? ((Value * (__thiscall *)(Value *, const Value *)) FUN_00982A50)(p, value) : 0;
        values.Append(p);
    }
    guard.FUN_009B5D80();
}
