// Lazily creates the object cached in DAT_00C4BDE0 and forwards it in ecx to FUN_00A0DB80.
int DAT_00C4BDE0;
int FUN_00A185D0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A186B0
void FUN_00A186B0()
{
  int v = DAT_00C4BDE0;
  if (v == 0) {
    v = FUN_00A185D0();
    DAT_00C4BDE0 = v;
  }
  FUN_00A0DB80(v);
}
