struct FeslObject {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF1544;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE438C[];
// FUNCTION: 0x0042AAB0
void __stdcall FUN_0042AAB0(FeslObject* self, char* param2) {
    char* p = DAT_00BF1544;
    self->FUN_0041FE20();
    self->unk18 = 0x61636374;
    self->FUN_00424690(DAT_00AE31D8, p);
    self->FUN_00424690(DAT_00AE438C, param2);
}
