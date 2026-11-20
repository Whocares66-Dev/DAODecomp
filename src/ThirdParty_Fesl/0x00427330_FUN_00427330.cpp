struct FeslTxn { int pad[6]; int unk18; void FUN_0041fe20(); void FUN_00424690(const char*, int); };
extern int DAT_00BF1850;
// FUNCTION: 0x00427330
void __stdcall FUN_00427330(FeslTxn* txn) {
    int value = DAT_00BF1850;
    txn->FUN_0041fe20();
    txn->unk18 = 0x66737973;
    txn->FUN_00424690("TXN", value);
}
