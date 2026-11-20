int DAT_00C4BDB0;
int FUN_00A13DB0();
void __fastcall FUN_00A0DB80(int self);

// Lazily creates the object cached in DAT_00C4BDB0 and forwards it to FUN_00A0DB80.
// FUNCTION: 0x00A14730
void FUN_00A14730()
{
  int v = DAT_00C4BDB0;
  if (v == 0) {
    v = FUN_00A13DB0();
    DAT_00C4BDB0 = v;
  }
  FUN_00A0DB80(v);
}
