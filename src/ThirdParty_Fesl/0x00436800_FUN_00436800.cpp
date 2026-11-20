namespace Fesl { struct FeslDate { int unk4, unk8, unkC; FeslDate(); }; }
struct Thing {
    int pad0[3]; Thing* atC; int pad1[(0x148 - 0x10) / 4]; Fesl::FeslDate date; int tail[(0x340 - 0x154) / 4];
    Thing(); void FUN_00436800(int); void FUN_004314F0(const Thing&); void FUN_004362D0();
};
Thing::Thing() {
    Thing* p = this; unsigned char* b = (unsigned char*)p;
    b[0x33c] = 0; b[0x33d] = 0; b[0] = 0; b[0x80] = 0;
    b[0xa0] = 0; b[0x120] = 0; b[0x124] = 0; b[0x128] = 0;
    b[0x150] = 0; b[0x183] = 0; b[0x1b6] = 0; b[0x236] = 0;
    b[0x2b6] = 0; b[0x2f6] = 0; *(int*)(b + 0x338) = 1;
}
// FUNCTION: 0x00436800
void Thing::FUN_00436800(int) {
    Thing* target = *(Thing**)(*(int*)((char*)this + 4) + 0x7c);
    target->atC->FUN_004314F0(Thing());
    FUN_004362D0();
}




