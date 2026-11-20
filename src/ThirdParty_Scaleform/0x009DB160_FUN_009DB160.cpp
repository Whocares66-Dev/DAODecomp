struct Operations {
    void (__thiscall *addRef)(void*);
    void (__fastcall *release)(void*, int);
};
struct RefObject { int unk0; int unk4; Operations* unk8; };
struct Pair { int unk0; RefObject* unk4; };

// Copies a pair and updates the reference count of its second member.
// FUNCTION: 0x009DB160
Pair* __fastcall FUN_009DB160(Pair* self, void*, const Pair* other) {
    self->unk4 = 0;
    self->unk0 = other->unk0;
    RefObject* ref = other->unk4;
    if (ref) ref->unk8->addRef(ref);
    if (self->unk4) self->unk4->unk8->release(self->unk4, 0);
    self->unk4 = other->unk4;
    return self;
}

