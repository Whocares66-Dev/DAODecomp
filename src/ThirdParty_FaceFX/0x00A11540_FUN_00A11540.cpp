// Lazily creates the object cached in DAT_00C4BD98 and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BD98;
int FUN_00A10760();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A11540
void FUN_00A11540()
{
  int v = DAT_00C4BD98;
  if (v == 0) {
    v = FUN_00A10760();
    DAT_00C4BD98 = v;
  }
  FUN_00A0DB80(v);
}
