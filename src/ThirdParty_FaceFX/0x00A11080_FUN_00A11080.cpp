int DAT_00C4BD80;
int FUN_00A10400();
void __fastcall FUN_00A0DB80(int self);

// Lazily creates the cached object and forwards it in ecx to FUN_00A0DB80.
// FUNCTION: 0x00A11080
void FUN_00A11080()
{
  int v = DAT_00C4BD80;
  if (v == 0) {
    v = FUN_00A10400();
    DAT_00C4BD80 = v;
  }
  FUN_00A0DB80(v);
}
