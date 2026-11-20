struct Inner { int pad[27]; int unk6C; };
struct State { int pad0[4]; Inner* unk10; int pad14[2]; int unk1C; };
// Checks whether the pointed-to object is inactive or missing.
// FUNCTION: 0x009DB930
bool __fastcall FUN_009DB930(State* self)
{
    return self->unk10->unk6C == 0 || self->unk1C == 0;
}
