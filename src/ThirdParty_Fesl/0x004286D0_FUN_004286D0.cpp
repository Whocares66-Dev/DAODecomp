struct TxnObject {
    int unk00[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
extern char* DAT_00BF1AE4;

struct FUN_004286D0_this {
    void FUN_00428640(TxnObject*, int, int, int, int, int, int, int);
    void Forward(TxnObject*, int, int, int, int, int, int, int);
};

// Forwards a transaction setup to the transaction object.
// FUNCTION: 0x004286D0
void FUN_004286D0_this::Forward(TxnObject* obj, int a, int b, int c,
                               int d, int e, int f, int g)
{
    char* global = DAT_00BF1AE4;
    obj->FUN_0041FE20();
    obj->unk18 = 0x72616e6b;
    obj->FUN_00424690("TXN", global);
    FUN_00428640(obj, a, b, c, d, e, f, g);
}
