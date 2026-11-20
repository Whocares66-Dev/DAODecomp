struct FeslObject {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF19D0;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE319C[];
extern const char DAT_00AE3C6C[];
// FUNCTION: 0x00427C20
void __stdcall FUN_00427C20(FeslObject* self, char* gameId, char* key) {
    char* txn = DAT_00BF19D0;
    self->FUN_0041FE20();
    self->unk18 = 0x6773756d;
    self->FUN_00424690(DAT_00AE31D8, txn);
    self->FUN_00424690(DAT_00AE319C, gameId);
    self->FUN_00424690(DAT_00AE3C6C, key);
}
