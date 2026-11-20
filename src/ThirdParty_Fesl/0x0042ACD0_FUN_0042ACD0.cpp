extern char* DAT_00BF1568;
struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, const char* value);
};
// Adds the standard transaction fields to the request.
// FUNCTION: 0x0042ACD0
void __stdcall FUN_0042ACD0(FeslTxnObj* txn, const char* unused, const char* tosVersion, const char* macAddr) {
    char* value = DAT_00BF1568;
    txn->FUN_0041FE20();
    txn->tag = 0x61636374;
    txn->FUN_00424690("TXN", value);
    txn->FUN_00424690("macAddr", macAddr);
    txn->FUN_00424690("consoleId", "012345678");
    if (tosVersion != 0)
        txn->FUN_00424690("tosVersion", tosVersion);
}
