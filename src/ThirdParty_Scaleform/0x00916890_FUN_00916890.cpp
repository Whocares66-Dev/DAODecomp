extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct StandIn {
    int pad0[10];
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    __forceinline unsigned char ReadByte() {
        _ReadWriteBarrier();
        *((unsigned char*)this + 0x15) = 0;
        if (unk2C - unk28 < 1) FUN_00915D20();
        return *(unsigned char*)(unk28++ + unk34);
    }
    int Lookup() const;
    void FUN_00915D20();
    __forceinline int Position() const { int p = unk28; p -= unk2C; p += unk30; return p; }
};
struct Stub;
extern char DAT_00b35f5c, DAT_00ae54fc, DAT_00aeeab0, DAT_00b48e64, DAT_00ae4128;
void FUN_00910540(Stub* s, int msg, ...);
extern const unsigned int __security_cookie;

// Formats buffered bytes as hexadecimal and printable characters.
// FUNCTION: 0x00916890
void __fastcall FUN_00916890(StandIn* self)
{
    unsigned char buffer[16];
    int index = 0;
    int limit = self->Lookup();
    if (self->Position() < limit) {
        do {
            unsigned int ch = self->ReadByte();
            FUN_00910540((Stub*)self, (int)&DAT_00b35f5c, ch);
            if (ch < 0x20 || ch > 0x7f) ch = '.';
            buffer[index] = ch;
            ++index;
            if (index >= 16) {
                FUN_00910540((Stub*)self, (int)&DAT_00aeeab0);
                limit = 0;
                do {
                    FUN_00910540((Stub*)self, (int)&DAT_00b48e64, (int)(char)buffer[limit]);
                    ++limit;
                } while (limit < 16);
                FUN_00910540((Stub*)self, (int)&DAT_00ae4128);
                index = 0;
            } else {
                FUN_00910540((Stub*)self, (int)&DAT_00ae54fc);
            }
            limit = self->Lookup();
        } while (self->Position() < limit);
        if (index > 0) FUN_00910540((Stub*)self, (int)&DAT_00ae4128);
    }
}
