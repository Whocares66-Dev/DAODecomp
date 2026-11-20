int DAT_00C4BD74;
int FUN_00A10250();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A10E30
void FUN_00A10E30()
{
  int v = DAT_00C4BD74;
  if (v == 0) {
    v = FUN_00A10250();
    DAT_00C4BD74 = v;
  }
  FUN_00A0DB80(v);
}
