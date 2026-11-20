struct FeslBuffer { int unk0; unsigned char* unk4; int pad8[256]; unsigned unk408; int unk40C; unsigned unk410; int unk414; };
struct FeslReader { int unk0; FeslBuffer* unk4; };
__forceinline void ReadValue(FeslBuffer* b, __int64& value) {
    if (*(volatile unsigned*)&b->unk410 + 4 > b->unk408) { b->unk414 = -1004; return; }
    unsigned char* data = b->unk4;
    if (b->unk414 == 0) {
        value = (__int64)data[b->unk410++] << 24;
        value |= (__int64)data[b->unk410++] << 16;
        value |= (__int64)data[b->unk410++] << 8;
        value |= data[b->unk410++];
    }
}
// Reads a big-endian four-byte value from the buffer.
// FUNCTION: 0x00436B80
void __fastcall FUN_00436B80(FeslReader* self, void*, unsigned* out) {
    __int64 value = 0;
    ReadValue(self->unk4, value);
    *out = (unsigned)value;
}

