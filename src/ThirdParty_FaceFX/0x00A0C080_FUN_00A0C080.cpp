int DAT_00C4BD50;
int FUN_00A0B8A0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A0C080
void FUN_00A0C080()
{
  int v = DAT_00C4BD50;
  if (v == 0) {
    v = FUN_00A0B8A0();
    DAT_00C4BD50 = v;
  }
  FUN_00A0DB80(v);
}
