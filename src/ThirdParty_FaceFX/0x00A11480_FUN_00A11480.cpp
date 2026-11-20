// Lazily creates the object cached in DAT_00C4BD94 and forwards it in ecx to FUN_00A0DB80.
int DAT_00C4BD94;
int FUN_00A106D0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A11480
void FUN_00A11480()
{
  int v = DAT_00C4BD94;
  if (v == 0) {
    v = FUN_00A106D0();
    DAT_00C4BD94 = v;
  }
  FUN_00A0DB80(v);
}
