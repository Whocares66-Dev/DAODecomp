struct RefObject { int unk0, unk4; void (__thiscall **unk8)(RefObject*); };
struct Value { int unk0, unk4; RefObject* unk8; };
// Copies three fields, invoking the referenced object's callback when present.
// FUNCTION: 0x009869A0
Value* __fastcall FUN_009869A0(Value* self, void*, const Value* other) {
    self->unk0 = other->unk0;
    self->unk4 = other->unk4;
    RefObject* p = other->unk8;
    if (p) p->unk8[0](p);
    self->unk8 = other->unk8;
    return self;
}
