// Fesl: tags the transaction object a1 with 'tcca' at +0x18, sends it with the "TXN" key
// (value from DAT_00BF15C8), then forwards all 13 stack arguments to the wrapper's own method.
// Stand-in classes: the names of the classes are not known from the exe.

extern char* DAT_00BF15C8;

struct FeslTxn {
    char pad0[0x18];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char* key, char* value);
};

struct FeslNet {
    void FUN_0042B6D0(FeslTxn* a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                      int a9, int a10, int a11, int a12, int a13);
    void FUN_0042E8D0(FeslTxn* a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                      int a9, int a10, int a11, int a12, int a13);
};

// FUNCTION: 0x0042E8D0
void FeslNet::FUN_0042E8D0(FeslTxn* a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                           int a9, int a10, int a11, int a12, int a13)
{
    char* tag = DAT_00BF15C8;
    a1->FUN_0041FE20();
    a1->unk18 = 0x61636374;
    a1->FUN_00424690("TXN", tag);
    FUN_0042B6D0(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
}
