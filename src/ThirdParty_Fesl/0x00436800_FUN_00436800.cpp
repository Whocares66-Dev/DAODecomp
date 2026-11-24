namespace Fesl { struct FeslDate { int unk4, unk8, unkC; FeslDate(); }; }
struct Thing {
    int pad0[3]; Thing* atC; int pad1[(0x148 - 0x10) / 4]; Fesl::FeslDate date; int tail[(0x340 - 0x154) / 4];
    Thing(); void FUN_00436800(int); void FUN_004314F0(const Thing&); void FUN_004362D0();
};

// FUNCTION: 0x00436800
void Thing::FUN_00436800(int) {
    Thing* target = *(Thing**)(*(int*)((char*)this + 4) + 0x7c);
    target->atC->FUN_004314F0(Thing());
    FUN_004362D0();
}




