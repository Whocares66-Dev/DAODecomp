int DAT_00C4BDD4;
int FUN_00A17CB0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A17D90
void FUN_00A17D90()
{
  int v = DAT_00C4BDD4;
  if (v == 0) {
    v = FUN_00A17CB0();
    DAT_00C4BDD4 = v;
  }
  FUN_00A0DB80(v);
}
