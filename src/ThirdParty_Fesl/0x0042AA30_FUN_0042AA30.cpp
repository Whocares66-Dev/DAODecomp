extern char* DAT_00BF1520;

struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, char* value);
};

// Starts a "TXN" transaction on the object: stamps the tag and calls the initializer.
// FUNCTION: 0x0042AA30
void __stdcall FUN_0042AA30(FeslTxnObj* param_1)
{
    char* pcVar1 = DAT_00BF1520;
    param_1->FUN_0041FE20();
    param_1->tag = 0x61636374;
    param_1->FUN_00424690("TXN", pcVar1);
}
