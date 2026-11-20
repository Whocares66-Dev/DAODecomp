struct FeslObject {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF1994;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3108[];
// FUNCTION: 0x00427B00
void __stdcall FUN_00427B00(FeslObject* self, char* param2) {
    char* p = DAT_00BF1994;
    self->FUN_0041FE20();
    self->unk18 = 0x6773756d;
    self->FUN_00424690(DAT_00AE31D8, p);
    self->FUN_00424690(DAT_00AE3108, param2);
}
