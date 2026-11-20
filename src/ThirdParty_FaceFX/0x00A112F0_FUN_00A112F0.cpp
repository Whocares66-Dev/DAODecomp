int DAT_00C4BD8C;
int FUN_00A105B0();
void __fastcall FUN_00A0DB80(int self);

// FUNCTION: 0x00A112F0
void FUN_00A112F0()
{
  int v = DAT_00C4BD8C;
  if (v == 0) {
    v = FUN_00A105B0();
    DAT_00C4BD8C = v;
  }
  FUN_00A0DB80(v);
}
