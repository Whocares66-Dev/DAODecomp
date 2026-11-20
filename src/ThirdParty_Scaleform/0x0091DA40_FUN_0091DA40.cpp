struct FUN_009166C0_this { void FUN_00916630(unsigned char*); void ReadNext(unsigned char*); };
struct FUN_0091DA40_this { char pad0[0x30]; FUN_009166C0_this sub; char pad31[0x2df]; FUN_009166C0_this* unk310; void FUN_0091DA40(unsigned char*, int); };
// Selects the stream and reads using the method selected by the version.
// FUNCTION: 0x0091DA40
void FUN_0091DA40_this::FUN_0091DA40(unsigned char* p, int n) {
 if (n <= 22) (unk310 ? unk310 : &sub)->FUN_00916630(p);
 else (unk310 ? unk310 : &sub)->ReadNext(p);
}
