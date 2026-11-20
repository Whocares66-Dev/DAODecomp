char* DAT_00BF1538;
struct FeslObject {
    void FUN_0041FE20();
    void FUN_00424690(const char*, char*);
    void FUN_004247C0(const char*, int, int);
};
// Builds the FESL transaction ticket fields.
// FUNCTION: 0x0042B160
void __stdcall FUN_0042B160(FeslObject* self, int a, int b) {
    char* value = DAT_00BF1538;
    self->FUN_0041FE20();
    *(int*)((char*)self + 0x18) = 0x61636374;
    self->FUN_00424690("TXN", value);
    self->FUN_004247C0("ticket", a, b);
}
