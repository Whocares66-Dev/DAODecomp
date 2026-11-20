struct FeslObject {
    void FUN_0041FE20();
    void FUN_00424580(const char*, int);
    int pad0[6];
    int unk18;
    int pad1[3];
    int unk28;
};
// FUNCTION: 0x00429660
void __stdcall FUN_00429660(FeslObject* self, int a, int b, int c) {
    self->FUN_0041FE20();
    self->unk18 = 0x44514547;
    self->unk28 = 3;
    self->FUN_00424580("LID", a);
    self->FUN_00424580("GID", b);
    self->FUN_00424580("PID", c);
}
