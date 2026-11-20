// Lazily creates the object cached in DAT_00C4BD84 and forwards it to FUN_00A0DB80.

int DAT_00C4BD84;
int FUN_00A10490();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A11150
void FUN_00A11150()
{
  int v = DAT_00C4BD84;
  if (v == 0) {
    v = FUN_00A10490();
    DAT_00C4BD84 = v;
  }
  FUN_00A0DB80(v);
}
