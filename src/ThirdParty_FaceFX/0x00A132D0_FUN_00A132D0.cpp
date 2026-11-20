// Lazily creates the object cached in DAT_00C4BDA8 and forwards it to FUN_00A0DB80.
int DAT_00C4BDA8;
int FUN_00A13220();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A132D0
void FUN_00A132D0()
{
  int v = DAT_00C4BDA8;
  if (v == 0) {
    v = FUN_00A13220();
    DAT_00C4BDA8 = v;
  }
  FUN_00A0DB80(v);
}
