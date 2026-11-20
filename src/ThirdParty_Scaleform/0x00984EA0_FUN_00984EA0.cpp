// Calls FUN_009A0690 with the argument on the stack and this in ecx, then sets bit 0x40 of the word at +0x2a.
struct Obj0984 {
    void FUN_009A0690(int a);
    void FUN_00984EA0(int a);
    char pad0[0x2a];
    unsigned short flags2a;
};

// FUNCTION: 0x00984EA0
void Obj0984::FUN_00984EA0(int a) {
    FUN_009A0690(a);
    flags2a |= 0x40;
}
