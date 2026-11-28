struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};

struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};

struct RefPtr
{
    Ref *unk0;

    __forceinline RefPtr &operator=(const RefPtr &other)
    {
        if (other.unk0)
            other.unk0->unk8->add(other.unk0);
        if (unk0)
            unk0->unk8->release(unk0, 0);
        unk0 = other.unk0;
        return *this;
    }
};

struct State
{
    char pad0[0x14];
    RefPtr unk14;
    char pad18[0x18];
    RefPtr unk30;
    Ref *unk34;
};

// Updates the current and previous references and synchronizes the reference at
// offset 0x14.
// FUNCTION: 0x00933E20
void __fastcall FUN_00933E20(State *self, void *, Ref *value)
{
    if (value != self->unk30.unk0)
    {
        Ref *first = (Ref *volatile &)self->unk30.unk0;
        if (first)
            first->unk8->add(first);
        if (self->unk34)
            self->unk34->unk8->release(self->unk34, 0);
        self->unk34 = self->unk30.unk0;
        if (value)
            value->unk8->add(value);
        if (self->unk30.unk0)
            self->unk30.unk0->unk8->release(self->unk30.unk0, 0);
        self->unk30.unk0 = value;
        self->unk14 = self->unk30;
    }
}
