struct FeslTxn {
    int pad0[6];
    int type;
    void FUN_0041FE20();
    void FUN_00424690(const char*, void*);
};
extern void* DAT_00BF1868;
extern const char DAT_00AE31D8[];

// Sets up a transaction packet and labels it TXN.
// FUNCTION: 0x00427360
void __stdcall FUN_00427360(FeslTxn* txn)
{
    void* value = DAT_00BF1868;
    txn->FUN_0041FE20();
    txn->type = 0x66737973;
    txn->FUN_00424690(DAT_00AE31D8, value);
}
