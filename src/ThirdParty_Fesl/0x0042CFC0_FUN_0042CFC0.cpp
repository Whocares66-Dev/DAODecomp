extern char* DAT_00BF1AB4;
struct TxnObject {
  int pad[6]; int unk18;
  void FUN_0041FE20();
  void FUN_00424690(const char*, char*);
  void FUN_0042CF20(void*, int, unsigned, int, int, int);
  void FUN_0042CFC0(void*, int, unsigned, int, int, int);
};
// Initializes a transaction and forwards it with five parameters.
// FUNCTION: 0x0042CFC0
void TxnObject::FUN_0042CFC0(void* a, int b, unsigned c, int d, int e, int f) {
  char* value = DAT_00BF1AB4;
  TxnObject* txn = (TxnObject*)a;
  txn->FUN_0041FE20();
  (txn->unk18 = 0x72616e6b, txn)->FUN_00424690("TXN", value);
  FUN_0042CF20(a, b, c, d, e, f);
}
