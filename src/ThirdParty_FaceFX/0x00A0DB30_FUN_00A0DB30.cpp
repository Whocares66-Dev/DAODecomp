int DAT_00C4BD54;
int FUN_00A0D880();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A0DB30
void FUN_00A0DB30()
{
  int v = DAT_00C4BD54;
  if (v == 0) {
    v = FUN_00A0D880();
    DAT_00C4BD54 = v;
  }
  FUN_00A0DB80(v);
}
