struct Thing {
    int pad[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};
struct Thing2 {
    void FUN_0042CF20(Thing*, void*, int, unsigned, int, int);
    void FUN_0042D1D0(Thing*, void*, int, unsigned, int, int);
};
extern char* DAT_00BF1AC0;
// Initializes a transaction and forwards it with the supplied arguments.
// FUNCTION: 0x0042D1D0
void Thing2::FUN_0042D1D0(Thing* txn, void* arg2, int arg3, unsigned arg4, int arg5, int arg6) {
    char* value = DAT_00BF1AC0;
    txn->FUN_0041FE20();
    txn->unk18 = 0x72616e6b;
    txn->FUN_00424690("TXN", value);
    FUN_0042CF20(txn, arg2, arg3, arg4, arg5, arg6);
}

