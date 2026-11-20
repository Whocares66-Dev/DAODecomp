extern char* DAT_00BF176C;

struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, char* value);
};

// Starts a transaction object with the "knhc" tag and TXN name.
// FUNCTION: 0x00426F30
void __stdcall FUN_00426F30(FeslTxnObj* param_1)
{
    char* value = DAT_00BF176C;
    param_1->FUN_0041FE20();
    param_1->tag = 0x63686e6b;
    param_1->FUN_00424690("TXN", value);
}
