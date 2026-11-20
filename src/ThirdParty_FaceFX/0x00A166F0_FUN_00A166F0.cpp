// Lazily creates the object cached in DAT_00C4BDC4 and forwards it in ecx to FUN_00A0DB80.

int DAT_00C4BDC4;
int FUN_00A16310();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A166F0
void FUN_00A166F0()
{
  int v = DAT_00C4BDC4;
  if (v == 0) {
    v = FUN_00A16310();
    DAT_00C4BDC4 = v;
  }
  FUN_00A0DB80(v);
}
