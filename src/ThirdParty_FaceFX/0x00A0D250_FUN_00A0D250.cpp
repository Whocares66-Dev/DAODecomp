// Lazily creates the object cached in DAT_00C4BD58 and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BD58;
int FUN_00A0D1A0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A0D250
void FUN_00A0D250()
{
  int v = DAT_00C4BD58;
  if (v == 0) {
    v = FUN_00A0D1A0();
    DAT_00C4BD58 = v;
  }
  FUN_00A0DB80(v);
}
