extern char* DAT_00BF14E4;

struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, char* value);
};

// Starts a transaction with a country code.
// FUNCTION: 0x0042A7C0
void __stdcall FUN_0042A7C0(FeslTxnObj* txn, char* countryCode)
{
    char* value = DAT_00BF14E4;
    txn->FUN_0041FE20();
    txn->tag = 0x61636374;
    txn->FUN_00424690("TXN", value);
    if (countryCode != 0) {
        txn->FUN_00424690("countryCode", countryCode);
    }
}
