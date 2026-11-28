typedef void(__thiscall *RefFunc)(void *);
typedef struct
{
    int unk0;
    int unk4;
    RefFunc *unk8;
} RefObject;
typedef struct
{
    int unk0;
    int unk4;
    RefObject *unk8;
    int unkC;
    int unk10;
} Value;
// Copies the value and updates its referenced object.
// FUNCTION: 0x009254D0
Value *__fastcall FUN_009254D0(Value *self, int, const Value *other)
{
    self->unk0 = other->unk0;
    self->unk4 = other->unk4;
    RefObject *p = other->unk8;
    if (p)
        p->unk8[0](p);
    if (self->unk8)
        ((void(__fastcall *)(void *, int))self->unk8->unk8[1])(self->unk8, 0);
    self->unk8 = other->unk8;
    self->unkC = other->unkC;
    self->unk10 = other->unk10;
    return self;
}
