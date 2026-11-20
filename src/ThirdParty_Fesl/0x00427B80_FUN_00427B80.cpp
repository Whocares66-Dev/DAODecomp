struct FeslTxn {
    int pad[6]; int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF19C4;
// Forwards transaction fields into the request.
// FUNCTION: 0x00427B80
void __stdcall FUN_00427B80(FeslTxn* self, char* gameId, char* teamId) {
    char* txn = DAT_00BF19C4;
    self->FUN_0041FE20();
    self->unk18 = 0x6773756d;
    self->FUN_00424690("TXN", txn);
    self->FUN_00424690("gameId", gameId);
    self->FUN_00424690("teamId", teamId);
}

