// Candidate for 0x0042A790 FUN_0042A790. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern char* DAT_00BF14D8;

// Stand-in for the object: a stored tag at +0x18 and two methods it calls.
struct FeslTxnObj {
    char pad0[0x18];
    unsigned int tag;
    void FUN_0041FE20();
    void FUN_00424690(const char* name, char* value);
};

// Starts a "TXN" transaction on the object: stamps the tag and calls the initializer.
// FUNCTION: 0x0042A790
void __stdcall FUN_0042A790(FeslTxnObj* param_1)
{
    char* pcVar1 = DAT_00BF14D8;
    param_1->FUN_0041FE20();
    param_1->tag = 0x61636374;
    param_1->FUN_00424690("TXN", pcVar1);
}
