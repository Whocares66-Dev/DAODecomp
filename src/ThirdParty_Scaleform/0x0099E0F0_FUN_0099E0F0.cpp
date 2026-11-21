struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct State { char pad0[0x14]; Ref* unk14; Ref* unk18; Ref* unk1C; Ref* unk20; };
// Updates four references and returns a mask of changes to the last three.
// FUNCTION: 0x0099E0F0
unsigned char __fastcall FUN_0099E0F0(State* self, int, Ref* a, Ref* b, Ref* c, Ref* d) {
    unsigned char result = 0;
    if (self->unk14 != a) { if (a) a->unk8->add(a); if (self->unk14) self->unk14->unk8->release(self->unk14, 0); self->unk14 = a; }
    if (self->unk18 != b) { result = 1; if (b) b->unk8->add(b); if (self->unk18) self->unk18->unk8->release(self->unk18, 0); self->unk18 = b; }
    if (self->unk1C != c) { result |= 2; if (c) c->unk8->add(c); if (self->unk1C) self->unk1C->unk8->release(self->unk1C, 0); self->unk1C = c; }
    if (self->unk20 != d) { result |= 3; if (d) d->unk8->add(d); if (self->unk20) self->unk20->unk8->release(self->unk20, 0); self->unk20 = d; }
    return result;
}
