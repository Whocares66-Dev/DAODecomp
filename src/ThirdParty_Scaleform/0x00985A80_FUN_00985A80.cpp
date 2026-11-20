double FUN_00920130(double);
float FUN_00920110(float);
typedef struct { char pad0[0x26]; unsigned short unk26; unsigned short unk28; unsigned short unk2A; } Fields;
// Sets a 16-bit field from a float, saturating at 65535.
// FUNCTION: 0x00985A80
void __fastcall FUN_00985A80(Fields* self, void*, float value) {
    unsigned short result;
    if (value < FUN_00920130(65536.0)) {
        result = (unsigned short)FUN_00920110(value);
    } else {
        result = 0xffff;
    }
    self->unk2A |= 8;
    self->unk26 = result;
}
