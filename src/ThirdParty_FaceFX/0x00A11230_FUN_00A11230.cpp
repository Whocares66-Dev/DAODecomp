int DAT_00C4BD88;
int FUN_00A10520();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A11230
void FUN_00A11230()
{
  int v = DAT_00C4BD88;
  if (v == 0) {
    v = FUN_00A10520();
    DAT_00C4BD88 = v;
  }
  FUN_00A0DB80(v);
}
