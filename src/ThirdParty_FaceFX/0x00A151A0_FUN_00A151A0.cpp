int DAT_00C4BDB8;
int FUN_00A150F0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A151A0
// Lazily creates the object cached in DAT_00C4BDB8 and forwards it in ecx to FUN_00A0DB80.
void FUN_00A151A0()
{
  int v = DAT_00C4BDB8;
  if (v == 0) {
    v = FUN_00A150F0();
    DAT_00C4BDB8 = v;
  }
  FUN_00A0DB80(v);
}
