struct FeslObject {
    int pad[6]; int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, const char*);
};
extern char* DAT_00BF1934;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE3108[];
extern const char DAT_00AE2F38[];
// Forwards transaction fields into the request.
// FUNCTION: 0x004279C0
void __stdcall FUN_004279C0(FeslObject* self, char* sessionId, char* type) {
    char* txn = DAT_00BF1934;
    self->FUN_0041FE20();
    self->unk18 = 0x6773756d;
    self->FUN_00424690(DAT_00AE31D8, txn);
    self->FUN_00424690(DAT_00AE3108, sessionId);
    self->FUN_00424580(DAT_00AE2F38, type);
}
