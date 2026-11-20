int DAT_00C4BDD0;
int FUN_00A17AA0();
void __fastcall FUN_00A0DB80(int self);

// Lazily creates and caches the object, then forwards it in ecx to FUN_00A0DB80.
// FUNCTION: 0x00A17BE0
void FUN_00A17BE0()
{
  int v = DAT_00C4BDD0;
  if (v == 0) {
    v = FUN_00A17AA0();
    DAT_00C4BDD0 = v;
  }
  FUN_00A0DB80(v);
}
