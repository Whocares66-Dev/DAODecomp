struct FeslTxn {
    char pad[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, void*);
};
extern void* DAT_00BF1760;
extern const char DAT_00AE31D8[];
// Forwards transaction chunk setup and labels it TXN.
// FUNCTION: 0x00426F00
void __stdcall FUN_00426F00(FeslTxn* txn) {
    void* chunks = DAT_00BF1760;
    txn->FUN_0041FE20();
    txn->unk18 = 0x63686e6b;
    txn->FUN_00424690(DAT_00AE31D8, chunks);
}
