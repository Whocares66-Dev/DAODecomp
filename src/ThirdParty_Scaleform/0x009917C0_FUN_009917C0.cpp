struct UnknownObject {
    char pad0[0x44];
    float unk44;
    char pad48[4];
    float unk4C;
    char pad50[0xb8];
    unsigned unk108;
    char pad10C[0x41];
    unsigned char unk14D;
};
int FUN_00990C10(int);
bool __fastcall FUN_009913E0(UnknownObject*);
// Computes a nonnegative remaining value from the object's timing fields.
// FUNCTION: 0x009917C0
unsigned __fastcall FUN_009917C0(UnknownObject* self) {
    if (self->unk14D & 8) return 0;
    int adjustment;
    if (!FUN_009913E0(self)) adjustment = FUN_00990C10(60);
    else adjustment = 0;
    float zero = 0.0f;
    float base = self->unk108 > 0 ? (float)self->unk108 : zero;
    float delta = self->unk4C - self->unk44;
    float value = base - delta + adjustment;
    float result = value < zero ? zero : value; value = result;
    return (unsigned)value;
}


