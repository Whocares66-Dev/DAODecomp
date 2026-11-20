struct FeslTxn {
    int pad[6]; int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
    void FUN_00424580(const char*, int);
};
extern char* DAT_00BF19DC;
// Forwards transaction fields into the request.
// FUNCTION: 0x00427BD0
void __stdcall FUN_00427BD0(FeslTxn* self, char* gameId, int chunkSize) {
    char* txn = DAT_00BF19DC;
    self->FUN_0041FE20();
    self->unk18 = 0x6773756d;
    self->FUN_00424690("TXN", txn);
    self->FUN_00424690("gameId", gameId);
    self->FUN_00424580("chunkSize", chunkSize);
}
