int DAT_00C4BD78;
int FUN_00A102E0();
void __fastcall FUN_00A0DB80(int self);

// Lazily creates the object cached in DAT_00C4BD78 and forwards it in ecx to FUN_00A0DB80.
// FUNCTION: 0x00A10EF0
void FUN_00A10EF0()
{
  int v = DAT_00C4BD78;
  if (v == 0) {
    v = FUN_00A102E0();
    DAT_00C4BD78 = v;
  }
  FUN_00A0DB80(v);
}
