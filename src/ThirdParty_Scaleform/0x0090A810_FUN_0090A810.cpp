typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual int f24(void*, int);
} Stream;
typedef struct { char* unk0; int unk4; int unk8; int unkC; int unk10; Stream* unk14; char unk18[4096]; } Buffer;
typedef struct { int pad0[6]; Buffer* unk18; } Input;
// Reads a 4096-byte block into the buffer and resets its cursor on success.
// FUNCTION: 0x0090A810
bool FUN_0090A810(Input* input) {
    Buffer* buffer = input->unk18;
    if (buffer->unk14->f24(buffer->unk18, 0x1000) != 0x1000) return false;
    buffer->unk0 = buffer->unk18;
    buffer->unk4 = 0x1000;
    return true;
}
