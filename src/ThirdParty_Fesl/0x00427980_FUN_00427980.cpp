extern char* DAT_00BF1928;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3C24[];
struct FeslObject {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, const char*);
};
// Sets the transaction marker and adds TXN and numberOfReporters fields.
// FUNCTION: 0x00427980
void __stdcall FUN_00427980(FeslObject* self, const char* param2) {
    char* value = DAT_00BF1928;
    self->FUN_0041FE20();
    self->unk18 = 0x6773756d;
    self->FUN_00424690(DAT_00AE31D8, value);
    self->FUN_00424580(DAT_00AE3C24, param2);
}
