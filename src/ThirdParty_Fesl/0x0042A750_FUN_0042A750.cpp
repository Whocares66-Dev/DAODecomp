extern char* DAT_00BF14CC;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE39B8[];
struct FeslObject {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
// FUNCTION: 0x0042A750
void __stdcall FUN_0042A750(FeslObject* self, char* param2) {
    char* p = DAT_00BF14CC;
    self->FUN_0041FE20();
    self->unk18 = 0x61636374;
    self->FUN_00424690(DAT_00AE31D8, p);
    self->FUN_00424690(DAT_00AE39B8, param2);
}
