int DAT_00C4BDA4;
int FUN_00A12DC0();
void __fastcall FUN_00A0DB80(int self);

// Lazily creates the object cached in DAT_00C4BDA4 and forwards it in ecx to FUN_00A0DB80.
// FUNCTION: 0x00A12E90
void FUN_00A12E90()
{
  int v = DAT_00C4BDA4;
  if (v == 0) {
    v = FUN_00A12DC0();
    DAT_00C4BDA4 = v;
  }
  FUN_00A0DB80(v);
}
