int DAT_00C4BDC8;
int FUN_00A17230();
void __fastcall FUN_00A0DB80(int self);

// Lazily creates the object cached in DAT_00C4BDC8 and forwards it in ecx to FUN_00A0DB80.
// FUNCTION: 0x00A172E0
void FUN_00A172E0()
{
  int v = DAT_00C4BDC8;
  if (v == 0) {
    v = FUN_00A17230();
    DAT_00C4BDC8 = v;
  }
  FUN_00A0DB80(v);
}
