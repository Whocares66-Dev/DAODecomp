// Lazily creates the object cached in DAT_00C4BDC0 and forwards it in ecx to FUN_00A0DB80.
int DAT_00C4BDC0;
int FUN_00A15510();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A15670
void FUN_00A15670()
{
  int v = DAT_00C4BDC0;
  if (v == 0) {
    v = FUN_00A15510();
    DAT_00C4BDC0 = v;
  }
  FUN_00A0DB80(v);
}
