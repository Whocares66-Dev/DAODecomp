#include <windows.h>
struct RefCounted
{
    int unk0;
    int unk4;
    LONG unk8;
};
struct Value
{
    int unk0;
    int unk4;
    RefCounted *unk8;
    int unkC;
    int unk10;
};
// Copies a value and increments its referenced object's count.
// FUNCTION: 0x009A9CE0
Value *__fastcall FUN_009A9CE0(Value *self, void *, const Value *other)
{
    self->unk0 = other->unk0;
    self->unk4 = other->unk4;
    self->unk8 = other->unk8;
    InterlockedExchangeAdd(&self->unk8->unk8, 1);
    self->unkC = other->unkC;
    self->unk10 = other->unk10;
    return self;
}
